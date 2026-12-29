// Defines Watcom's register calling conventions, creates every function of the map, analyses the code, and writes
// the decompiled text of each part to <units>/<part>/code.c.
// Arguments: <functions.tsv> <labels.tsv> <units directory>
//   functions.tsv: address, "watcall", "cdecl", "variadic", "stackcheck", "helper" or "name", argument registers,
//   parameter count, name, part (empty for the runtime)
//   labels.tsv: address, name of a variable
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.database.SpecExtension;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.DataType;
import ghidra.program.model.data.Undefined4DataType;
import ghidra.program.model.data.VoidDataType;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Function.FunctionUpdateType;
import ghidra.program.model.listing.Parameter;
import ghidra.program.model.listing.ParameterImpl;
import ghidra.program.model.listing.ReturnParameterImpl;
import ghidra.program.model.symbol.SourceType;
import java.io.PrintWriter;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;

public class ExportUnits extends GhidraScript {
    private static final String[] REGISTERS = {"EAX", "EDX", "EBX", "ECX"};

    // A callee may change EAX and its argument registers. It preserves all others.
    private String prototype(int count) {
        StringBuilder in = new StringBuilder(), kept = new StringBuilder(), killed = new StringBuilder();
        for (int i = 0; i < 4; i++) {
            String register = "<register name=\"" + REGISTERS[i] + "\"/>";
            if (i < count) in.append("<pentry minsize=\"1\" maxsize=\"4\">").append(register).append("</pentry>");
            if (i == 0 || i < count) killed.append(register);
            else kept.append(register);
        }
        return "<prototype name=\"__watcall" + count + "\" extrapop=\"unknown\" stackshift=\"4\">"
            + "<input>" + in + "<pentry minsize=\"1\" maxsize=\"500\" align=\"4\"><addr offset=\"4\" space=\"stack\"/>"
            + "</pentry></input><output><pentry minsize=\"1\" maxsize=\"4\"><register name=\"EAX\"/></pentry></output>"
            + "<unaffected><register name=\"ESI\"/><register name=\"EDI\"/><register name=\"EBP\"/>"
            + "<register name=\"ESP\"/>" + kept + "</unaffected><killedbycall>" + killed + "</killedbycall></prototype>";
    }

    // Watcom's variadic functions take all arguments on the stack and keep every register except EAX. The stack
    // check takes its frame size on the stack, removes it, and keeps every register.
    private String stackPrototype(String name, String extrapop, boolean returns) {
        String kept = "";
        for (String register : new String[] {"EBX", "ECX", "EDX", "ESI", "EDI", "EBP", "ESP"})
            kept += "<register name=\"" + register + "\"/>";
        String eax = "<register name=\"EAX\"/>";
        return "<prototype name=\"" + name + "\" extrapop=\"" + extrapop + "\" stackshift=\"4\">"
            + "<input><pentry minsize=\"1\" maxsize=\"500\" align=\"4\"><addr offset=\"4\" space=\"stack\"/></pentry>"
            + "</input><output><pentry minsize=\"1\" maxsize=\"4\">" + eax + "</pentry></output>"
            + "<unaffected>" + (returns ? "" : eax) + kept + "</unaffected>"
            + (returns ? "<killedbycall>" + eax + "</killedbycall>" : "") + "</prototype>";
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        SpecExtension extensions = new SpecExtension(currentProgram);
        for (int i = 0; i <= 4; i++) extensions.addReplaceCompilerSpecExtension(prototype(i), monitor);
        extensions.addReplaceCompilerSpecExtension(stackPrototype("__watvar", "4", true), monitor);
        extensions.addReplaceCompilerSpecExtension(stackPrototype("__stackcheck", "8", false), monitor);
        extensions.addReplaceCompilerSpecExtension(stackPrototype("__helper", "4", false), monitor);

        List<String[]> rows = new ArrayList<>();
        for (String line : Files.readAllLines(Path.of(args[0]))) rows.add(line.split("\t", -1));
        for (String[] row : rows) {
            Address at = toAddr(Long.parseLong(row[0], 16));
            if (getInstructionAt(at) == null) disassemble(at);
            if (getFunctionAt(at) == null) createFunction(at, null);
        }
        analyzeChanges(currentProgram);

        for (String[] row : rows) {
            Function f = getFunctionAt(toAddr(Long.parseLong(row[0], 16)));
            if (f == null) continue;
            f.setName(row[4], SourceType.USER_DEFINED);
            if (row[1].equals("helper")) {
                apply(f, "__helper", 0, VoidDataType.dataType);
            } else if (row[1].equals("stackcheck")) {
                apply(f, "__stackcheck", 1, VoidDataType.dataType);
            } else if (row[1].equals("variadic")) {
                apply(f, "__watvar", 1, Undefined4DataType.dataType);
                f.setVarArgs(true);
            } else if (row[1].equals("watcall")) {
                apply(f, "__watcall" + row[2], Integer.parseInt(row[3]), Undefined4DataType.dataType);
            }
        }
        for (String line : Files.readAllLines(Path.of(args[1]))) {
            String[] label = line.split("\t", -1);
            createLabel(toAddr(Long.parseLong(label[0], 16)), label[1], true, SourceType.USER_DEFINED);
        }

        Map<String, List<Function>> parts = new TreeMap<>();
        for (String[] row : rows) {
            Function f = getFunctionAt(toAddr(Long.parseLong(row[0], 16)));
            if (f != null && !row[5].isEmpty()) parts.computeIfAbsent(row[5], k -> new ArrayList<>()).add(f);
        }
        DecompInterface decompiler = new DecompInterface();
        DecompileOptions options = new DecompileOptions();
        decompiler.setOptions(options);
        decompiler.openProgram(currentProgram);
        int written = 0, failed = 0;
        for (Map.Entry<String, List<Function>> part : parts.entrySet()) {
            Path folder = Path.of(args[2], part.getKey());
            Files.createDirectories(folder);
            try (PrintWriter out = new PrintWriter(folder.resolve("code.c").toFile())) {
                for (Function f : part.getValue()) {
                    DecompileResults result = decompiler.decompileFunction(f, 120, monitor);
                    out.println("//// 0x" + f.getEntryPoint());
                    if (result.decompileCompleted()) {
                        out.println(result.getDecompiledFunction().getC());
                        written++;
                    } else {
                        out.println("// " + result.getErrorMessage());
                        failed++;
                    }
                }
            }
        }
        decompiler.dispose();
        println("ExportUnits: " + written + " functions written, " + failed + " failed");
    }

    private void apply(Function f, String convention, int count, DataType result) throws Exception {
        List<Parameter> parameters = new ArrayList<>();
        for (int i = 0; i < count; i++)
            parameters.add(new ParameterImpl("param_" + (i + 1), Undefined4DataType.dataType, currentProgram));
        f.updateFunction(convention, new ReturnParameterImpl(result, currentProgram), parameters,
            FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
    }
}

"""What CMake makes for mods/core (mods/CMakeLists.txt), for the test core.cpp: the list of the mods, with the one of the test,
and the font of the bar."""
import sys
from pathlib import Path

ROOT, out = Path(__file__).resolve().parents[2], Path(sys.argv[1])
font = (ROOT / "mods/core/fonts/FiraSansCondensed-Medium.ttf").read_bytes()
(out / "mods_list.h").write_text("MOD(test)\n")
(out / "font.c").write_text(f"const unsigned char g_barFont[] = {{{','.join(map(str, font))}}};\n"
                            "const int g_barFontSize = (int)sizeof g_barFont;\n")

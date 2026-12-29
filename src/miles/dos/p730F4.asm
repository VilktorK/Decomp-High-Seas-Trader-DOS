; p730F4.asm: the timer and interrupt layer of the Miles library (unit m730F4), NASM, 32-bit flat code.
;
; The original is hand-written, so it is written here in assembly: Watcom 9.5 has no assembler.
; The Miles API routines (AIL_ and Mss names) are __cdecl: the arguments are on the stack and the caller removes
; them. Each routine saves the registers that the original saves. Routines that use a frame use ebp.
;
; Register-to-register moves and ALU operations are written as db with the instruction in a comment: Watcom
; codes them with the load form (8B, 03, 2B, 3B), NASM picks the store form (89, 01, 29, 39) for the same operands.
; Segment-register moves from a 16-bit register carry the operand-size prefix 66, written as o16.
;
; Routines and what they take and return:
;   MssIncTimerLockCount, MssDecTimerLockCount  no arguments; change g_timerLockCount
;   MssTimerInterrupt       INT 08h handler: no arguments; ends with iretd, or with retf into the old vector
;   MssSetPitDivisor(divisor), MssSetPitInterval(microseconds)   program PIT channel 0
;   MssUpdateTimerInterval  no arguments
;   MssRestoreTimerVector   no arguments; restores INT 08h and PIT divisor 0
;   MssGetRealVect(vect), MssSetRealVect(vect, handler)           real-mode vectors through DPMI 0200h and 0201h
;   MssSetUse16Isr(irq, isr, dataSegment), MssRestoreUse16Isr(irq)  protected-mode ISR stub through DPMI 0204h/0205h
;   MssRestoreEflags(flags)  popfd of a value that MssSaveEflagsAndDisable returned
;   MssCallDriver(driver, function, inRegs, outRegs)   INT 66h through DPMI 0300h
;   MssWaitRetraces(retraces)  retraces in the argument, returns nothing
;   MssReadInterruptDepth, MssGetPitDivisor  return eax
;   MssAllocTimer(callback)  returns the handle in eax; 0xFFFFFFFF when all 15 slots are in use
;   MssSetTimerUser, MssReleaseTimer, MssStartTimer, MssStopTimer, MssSetTimerPeriod,
;   MssSetTimerFrequency, MssSetTimerDivisor   timers by handle (4 times the slot)
;   MssReleaseAllTimers, MssStartAllTimers, MssStopAllTimers  each handle 0x38 down to 0
;   MssLockTimerMemory      no arguments; locks the timer data and code (DPMI 0600h)
;
; Five routines that have rows of their own in data/map/functions.csv, each with its FUNCTION mark and a global label:
;   MssInstallTimerInterrupt  0x732FC; p73B5E jumps to it
;   MssUse16IsrStub           0x73478; the protected-mode ISR that MssSetUse16Isr installs
;   MssSaveEflagsAndDisable   0x73728; pushfd, pop eax, cli, ret
;   SwitchStackUnk, ResumeStackUnk   0x73741 and 0x73777; a stack switch and its resume
; The stub is 32-bit code: its 0x66 bytes are operand-size prefixes, not a 16-bit segment. Its immediates
; 0x9999 and 0x99999999 are placeholders that MssSetUse16Isr writes over at run time.

        segment _DATA public align=4 class=DATA use32
        group DGROUP _DATA

        ; GLOBAL: HST 0x00097D58
        global g_timerCallbacks
g_timerCallbacks: times 16 dd 0
        ; GLOBAL: HST 0x00097D98
        global g_timerState
g_timerState: times 15 dd 0
        ; GLOBAL: HST 0x00097DD4
        global g_chainTimerState
g_chainTimerState: dd 0
        ; GLOBAL: HST 0x00097DD8
        global g_timerElapsedUs
g_timerElapsedUs: times 16 dd 0
        ; GLOBAL: HST 0x00097E18
        global g_timerPeriodUs
g_timerPeriodUs: times 16 dd 0
        ; GLOBAL: HST 0x00097E58
        global g_timerPendingCalls
g_timerPendingCalls: times 15 dd 0
        ; GLOBAL: HST 0x00097E94
        global g_chainTimerPending
g_chainTimerPending: dd 0
        ; GLOBAL: HST 0x00097E98
        global g_timerUserValues
g_timerUserValues: times 16 dd 0
        ; GLOBAL: HST 0x00097ED8
        global g_oldTimerIsrOffset
g_oldTimerIsrOffset: dd 0
        ; GLOBAL: HST 0x00097EDC
        global g_oldTimerIsrSegment
g_oldTimerIsrSegment: dw 0
        ; GLOBAL: HST 0x00097EDE
        global g_oldTimerVectorUnk
g_oldTimerVectorUnk: dd 0
        ; GLOBAL: HST 0x00097EE2
        global g_pitDivisor
g_pitDivisor: dd 0
        ; GLOBAL: HST 0x00097EE6
        global g_timerIntervalUs
g_timerIntervalUs: dd 0
        ; GLOBAL: HST 0x00097EEA
        global g_timerInterruptDepth
g_timerInterruptDepth: dd 0
        ; GLOBAL: HST 0x00097EEE
        global g_timerLockCount
g_timerLockCount: dd 0
        ; GLOBAL: HST 0x00097EF2
        global g_timerDataSegment
g_timerDataSegment: dw 0
        ; GLOBAL: HST 0x00097EF4
        global g_installedIsrIrq
g_installedIsrIrq: dd 0
        ; GLOBAL: HST 0x00097EF8
        global g_savedIsrSelector
g_savedIsrSelector: dd 0
        ; GLOBAL: HST 0x00097EFC
        global g_savedIsrOffset
g_savedIsrOffset: dd 0
        ; GLOBAL: HST 0x00097F00
        global g_isrStack
g_isrStack: times 2560 db 0
        ; GLOBAL: HST 0x00098900
        global g_timerSavedSs
g_timerSavedSs: dw 0
        align 4, db 0
        ; GLOBAL: HST 0x00098904
        global g_timerSavedEsp
g_timerSavedEsp: dd 0
        ; GLOBAL: HST 0x00098908
        global g_driverTimerBusy
g_driverTimerBusy: dd 0

        segment _TEXT public align=4 class=CODE use32

        extern MssLockTimerCallbacks
        extern MssUnlockTimerCallbacks
        extern MssLockLinearRange
        extern AIL_set_timer_period
        extern AIL_start_timer
        extern AIL_stop_timer
        extern AIL_release_timer_handle

; FUNCTION: HST 0x000730F4
        global MssIncTimerLockCount
MssIncTimerLockCount:
        push ebx
        push esi
        push edi
        inc dword [g_timerLockCount]
        pop edi
        pop esi
        pop ebx
        ret

; FUNCTION: HST 0x00073101
        global MssDecTimerLockCount
MssDecTimerLockCount:
        push ebx
        push esi
        push edi
        dec dword [g_timerLockCount]
        pop edi
        pop esi
        pop ebx
        ret

; FUNCTION: HST 0x0007310E
        global MssTimerInterrupt
MssTimerInterrupt:
        cmp dword [cs:g_timerInterruptDepth], 0
        ja near NestedTimerInterrupt
        pushad
        push ds
        push es
        push fs
        push gs
        db 0x8B, 0xEC                   ; mov ebp, esp
        cld
        db 0x66                         ; operand-size prefix, before the cs: prefix that NASM writes
        mov ds, [cs:g_timerDataSegment]
        db 0x66
        mov es, [cs:g_timerDataSegment]
        inc dword [g_timerInterruptDepth]
        mov [g_timerSavedSs], ss
        mov dword [g_timerSavedEsp], esp
        mov ax, ds
        o16 mov ss, ax
        mov esp, g_timerSavedSs
        mov edx, dword [g_timerIntervalUs]
        mov edi, 0
TimerScanLoop:
        cmp dword [edi + g_timerState], 2
        jne TimerScanNext
        mov eax, dword [edi + g_timerElapsedUs]
        db 0x03, 0xC2                   ; add eax, edx
        cmp eax, dword [edi + g_timerPeriodUs]
        jb TimerScanStore
        sub eax, dword [edi + g_timerPeriodUs]
        inc dword [edi + g_timerPendingCalls]
TimerScanStore:
        mov dword [edi + g_timerElapsedUs], eax
TimerScanNext:
        add edi, 4
        cmp edi, 0x40
        jb TimerScanLoop
        mov al, 0x20
        out 0x20, al
        sti
        cmp dword [g_timerLockCount], 0
        jg ChainCheck
        mov edi, 0
CallbackLoop:
        cmp dword [edi + g_timerPendingCalls], 0
        je CallbackNext
        dec dword [edi + g_timerPendingCalls]
        db 0x8B, 0xF4                   ; mov esi, esp
        mov eax, dword [edi + g_timerUserValues]
        push eax
        call dword [edi + g_timerCallbacks]
        db 0x8B, 0xE6                   ; mov esp, esi
        jmp CallbackLoop
CallbackNext:
        add edi, 4
        cmp edi, 0x3c
        jb CallbackLoop
ChainCheck:
        cmp dword [g_chainTimerPending], 0
        je TimerExit
        dec dword [g_chainTimerPending]
        dec dword [g_timerInterruptDepth]
        mov ss, [g_timerSavedSs]
        mov esp, dword [g_timerSavedEsp]
        mov ecx, dword [g_oldTimerIsrOffset]
        movzx eax, word [g_oldTimerIsrSegment]
        db 0x8B, 0xE5                   ; mov esp, ebp
        xchg dword [ebp + 0x28], ecx
        xchg dword [ebp + 0x2c], eax
        pop gs
        pop fs
        pop es
        pop ds
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ebx
        pop edx
        retf
TimerExit:
        dec dword [g_timerInterruptDepth]
        mov ss, [g_timerSavedSs]
        mov esp, dword [g_timerSavedEsp]
        db 0x8B, 0xE5                   ; mov esp, ebp
        pop gs
        pop fs
        pop es
        pop ds
        popad
        iretd
NestedTimerInterrupt:
        push eax
        mov al, 0x20
        out 0x20, al
        pop eax
        iretd

; FUNCTION: HST 0x00073234
        global MssSetPitDivisor
MssSetPitDivisor:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        pushfd
        cli
        mov al, 0x36
        out 0x43, al
        mov eax, dword [ebp + 8]
        mov dword [g_pitDivisor], eax
        jmp PitLowByte
PitLowByte:
        out 0x40, al
        db 0x8A, 0xC4                   ; mov al, ah
        jmp PitHighByte
PitHighByte:
        out 0x40, al
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        test byte [ebp + 5], 2
        cli
        je PitRestoreDone
        sti
PitRestoreDone:
        pop ebp
        popfd
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x00073264
        global MssSetPitInterval
MssSetPitInterval:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        mov eax, 0
        cmp dword [ebp + 8], 0xd68d
        jae PitIntervalDivisor
        mov eax, dword [ebp + 8]
        mov ebx, 0x20bc
        mov ecx, 0x2710
        mul ecx
        div ebx
PitIntervalDivisor:
        push eax
        call MssSetPitDivisor
        add esp, 4
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x00073297
        global MssUpdateTimerInterval
MssUpdateTimerInterval:
        push ebx
        push esi
        push edi
        push es
        call MssLockTimerCallbacks
        push ds
        pop es
        cld
        mov ecx, 0xffffffff
        mov edi, 0
ShortestPeriodLoop:
        cmp dword [edi + g_timerState], 0
        je ShortestPeriodNext
        mov eax, dword [edi + g_timerPeriodUs]
        db 0x3B, 0xC1                   ; cmp eax, ecx
        jae ShortestPeriodNext
        db 0x8B, 0xC8                   ; mov ecx, eax
ShortestPeriodNext:
        add edi, 4
        cmp edi, 0x40
        jb ShortestPeriodLoop
        cmp ecx, dword [g_timerIntervalUs]
        je IntervalUnchanged
        mov dword [g_timerIntervalUs], ecx
        push ecx
        call MssSetPitInterval
        add esp, 4
        mov eax, 0
        mov edi, g_timerElapsedUs
        mov ecx, 0x10
        rep stosd
IntervalUnchanged:
        call MssUnlockTimerCallbacks
        pop es
        pop edi
        pop esi
        pop ebx
        ret

; FUNCTION: HST 0x000732FC
        global MssInstallTimerInterrupt
; MssInstallTimerInterrupt (0x732FC) is the row after MssUpdateTimerInterval. It saves the
; flags, locks the timer memory, clears the timer tables, hooks INT 08h to MssTimerInterrupt and starts the chain
; timer (entry 15) with AIL_set_timer_period(15, 54925). p73B5E jumps to it.
MssInstallTimerInterrupt:
        push ebx
        push esi
        push edi
        push es
        pushfd
        cli
        push ds
        pop es
        cld
        o16 mov [g_timerDataSegment], ds
        o16 mov es, [g_timerDataSegment]
        call MssLockTimerMemory
        mov dword [g_timerInterruptDepth], 0
        mov dword [g_timerLockCount], 0
        mov dword [g_timerIntervalUs], 0xffffffff
        mov dword [g_installedIsrIrq], 0xffffffff
        mov eax, 0
        mov edi, g_timerState
        mov ecx, 0x10
        rep stosd
        mov edi, g_timerElapsedUs
        mov ecx, 0x10
        rep stosd
        mov edi, g_timerPeriodUs
        mov ecx, 0x10
        rep stosd
        mov edi, g_timerPendingCalls
        mov ecx, 0x10
        rep stosd
        mov eax, 8
        push eax
        db 0x8B, 0xD8                   ; mov ebx, eax
        mov eax, 0x200
        int 0x31
        shl ecx, 0x10
        db 0x66, 0x8B, 0xCA             ; mov cx, dx
        pop eax
        push ecx
        mov ah, 0x35
        push es
        int 0x21
        mov dx, es
        pop es
        pop ecx
        mov dword [g_oldTimerIsrOffset], ebx
        mov word [g_oldTimerIsrSegment], dx
        mov dword [g_oldTimerVectorUnk], ecx
        mov eax, 8
        mov edx, MssTimerInterrupt
        mov bx, cs
        mov ah, 0x25
        push ds
        o16 mov ds, bx
        int 0x21
        pop ds
        mov dword [g_chainTimerState], 2
        push 0xd68d
        push 0x3c
        call AIL_set_timer_period
        add esp, 8
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        test byte [ebp + 5], 2
        cli
        je InstallRestoreDone
        sti
InstallRestoreDone:
        pop ebp
        popfd
        pop es
        pop edi
        pop esi
        pop ebx
        ret

; FUNCTION: HST 0x000733EA
        global MssRestoreTimerVector
MssRestoreTimerVector:
        push ebx
        push esi
        push edi
        pushfd
        cli
        push 0
        call MssSetPitDivisor
        add esp, 4
        mov eax, 8
        mov edx, dword [g_oldTimerIsrOffset]
        movzx ebx, word [g_oldTimerIsrSegment]
        mov ah, 0x25
        push ds
        o16 mov ds, bx
        int 0x21
        pop ds
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        test byte [ebp + 5], 2
        cli
        je RestoreVectorDone
        sti
RestoreVectorDone:
        pop ebp
        popfd
        pop edi
        pop esi
        pop ebx
        ret

; FUNCTION: HST 0x00073425
        global MssGetRealVect
MssGetRealVect:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        mov eax, dword [ebp + 8]
        push eax
        db 0x8B, 0xD8                   ; mov ebx, eax
        mov eax, 0x200
        int 0x31
        shl ecx, 0x10
        db 0x66, 0x8B, 0xCA             ; mov cx, dx
        pop eax
        push ecx
        mov ah, 0x35
        push es
        int 0x21
        mov dx, es
        pop es
        pop ecx
        db 0x8B, 0xC1                   ; mov eax, ecx
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x00073451
        global MssSetRealVect
MssSetRealVect:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        mov eax, dword [ebp + 8]
        mov ebx, dword [ebp + 0xc]
        db 0x8B, 0xCB                   ; mov ecx, ebx
        shr ecx, 0x10
        db 0x8B, 0xD3                   ; mov edx, ebx
        and edx, 0xffff
        db 0x8B, 0xD8                   ; mov ebx, eax
        mov eax, 0x201
        int 0x31
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x00073478
        global MssUse16IsrStub
; The protected-mode ISR stub at 0x73478 (MssUse16IsrStub, 32-bit code). MssSetUse16Isr writes the placeholders
; below. Offsets from the stub start: +0x07 the data selector, +0x16 the stack selector, +0x1C the stack top,
; +0x32 the return point (stub + 0x4A, relative to the stub's selector), +0x3C the code selector of the 16-bit ISR,
; +0x43 the dataSegment argument. The 16-bit far return (66 CB at +0x48) enters the ISR; the code from +0x4A on
; restores the registers and ends with iretd.
MssUse16IsrStub:
        push ds
        push es
        push eax
        push ebx
        push ecx
        mov ax, 0x9999
        o16 mov ds, ax
        o16 mov es, ax
        mov bx, ss
        db 0x8B, 0xCC                   ; mov ecx, esp
        mov ax, 0x9999
        o16 mov ss, ax
        mov esp, 0x99999999
        pushfw
        pop ax
        mov [esp - 2], ax
        mov [esp - 4], cs
        mov word [esp - 6], 0x9999
        sub esp, 6
        mov word [esp - 2], 0x9999
        mov word [esp - 4], 0x9999
        sub esp, 4
        o16 retf
        o16 mov ss, bx
        db 0x8B, 0xE1                   ; mov esp, ecx
        pop ecx
        pop ebx
        pop eax
        pop es
        pop ds
        iretd

; FUNCTION: HST 0x000734CD
        global MssSetUse16Isr
MssSetUse16Isr:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        add esp, -0x1c
        push ebx
        push esi
        push edi
        push es
        cmp dword [g_installedIsrIrq], -1
        jne Use16Done
        mov edx, dword [ebp + 0xc]
        db 0x8B, 0xC2                   ; mov eax, edx
        and edx, 0xffff
        shr eax, 0x10
        shl eax, 4
        db 0x03, 0xC2                   ; add eax, edx
        mov dword [ebp - 4], eax
        mov eax, 0
        mov ecx, 1
        int 0x31
        and eax, 0xffff
        mov dword [ebp - 8], eax
        mov eax, 7
        mov ebx, dword [ebp - 8]
        mov cx, word [ebp - 2]
        mov dx, word [ebp - 4]
        int 0x31
        mov eax, 8
        mov ebx, dword [ebp - 8]
        mov ecx, 0
        mov edx, 0xffff
        int 0x31
        mov eax, 9
        mov ebx, dword [ebp - 8]
        mov edx, ds
        lar ecx, edx
        shr ecx, 8
        or cl, 8
        mov ch, 0
        int 0x31
        mov eax, 0
        mov ecx, 1
        int 0x31
        and eax, 0xffff
        mov dword [ebp - 0xc], eax
        mov eax, 7
        mov ebx, dword [ebp - 0xc]
        mov cx, word [ebp - 2]
        mov dx, word [ebp - 4]
        int 0x31
        mov eax, 8
        mov ebx, dword [ebp - 0xc]
        mov ecx, 0
        mov edx, 0xffff
        int 0x31
        mov eax, 9
        mov ebx, dword [ebp - 0xc]
        mov edx, ds
        lar ecx, edx
        shr ecx, 8
        mov ch, 0
        int 0x31
        mov eax, 0
        mov ecx, 1
        int 0x31
        and eax, 0xffff
        mov dword [ebp - 0x10], eax
        mov ecx, g_isrStack
        and ecx, 0xfffffff0
        mov eax, g_isrStack
        db 0x2B, 0xC1                   ; sub eax, ecx
        mov dword [ebp - 0x14], eax
        mov eax, 7
        mov ebx, dword [ebp - 0x10]
        db 0x8B, 0xD1                   ; mov edx, ecx
        and edx, 0xffff
        shr ecx, 0x10
        int 0x31
        mov eax, 8
        mov ebx, dword [ebp - 0x10]
        mov ecx, 0
        mov edx, 0xffff
        int 0x31
        mov eax, 9
        mov ebx, dword [ebp - 0x10]
        mov edx, ds
        lar ecx, edx
        shr ecx, 8
        mov ch, 0
        int 0x31
        mov eax, 0
        mov ecx, 1
        int 0x31
        and eax, 0xffff
        mov dword [ebp - 0x18], eax
        mov ecx, MssUse16IsrStub
        and ecx, 0xfffffff0
        mov eax, MssUse16IsrStub
        db 0x2B, 0xC1                   ; sub eax, ecx
        mov dword [ebp - 0x1c], eax
        mov eax, 7
        mov ebx, dword [ebp - 0x18]
        db 0x8B, 0xD1                   ; mov edx, ecx
        and edx, 0xffff
        shr ecx, 0x10
        int 0x31
        mov eax, 8
        mov ebx, dword [ebp - 0x18]
        mov ecx, 0xffff
        mov edx, 0xffff
        int 0x31
        mov eax, 9
        mov ebx, dword [ebp - 0x18]
        mov edx, ds
        lar ecx, edx
        shr ecx, 8
        or cl, 8
        mov ch, 0xc0
        int 0x31
        mov eax, dword [ebp - 0x14]
        add eax, 0x200
        mov dword [MssUse16IsrStub + 0x1c], eax
        mov eax, dword [ebp - 0x10]
        mov word [MssUse16IsrStub + 0x16], ax
        mov eax, dword [ebp - 0xc]
        mov word [MssUse16IsrStub + 7], ax
        mov eax, dword [ebp - 8]
        mov word [MssUse16IsrStub + 0x3c], ax
        mov eax, dword [ebp + 0x10]
        mov word [MssUse16IsrStub + 0x43], ax
        mov eax, 0x4a
        add eax, dword [ebp - 0x1c]
        mov word [MssUse16IsrStub + 0x32], ax
        mov ebx, dword [ebp + 8]
        mov dword [g_installedIsrIrq], ebx
        cmp ebx, 8
        jb Use16Vector
        add ebx, 0x60
Use16Vector:
        add ebx, 8
        push ebx
        mov eax, 0x204
        int 0x31
        and ecx, 0xffff
        mov dword [g_savedIsrSelector], ecx
        mov dword [g_savedIsrOffset], edx
        pop ebx
        mov eax, 0x205
        mov ecx, dword [ebp - 0x18]
        mov edx, dword [ebp - 0x1c]
        int 0x31
Use16Done:
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x000736E3
        global MssRestoreUse16Isr
MssRestoreUse16Isr:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        push es
        mov ebx, dword [ebp + 8]
        cmp ebx, -1
        je RestoreUse16Done
        cmp ebx, dword [g_installedIsrIrq]
        jne RestoreUse16Done
        cmp ebx, 8
        jb RestoreUse16Vector
        add ebx, 0x60
RestoreUse16Vector:
        add ebx, 8
        mov eax, 0x205
        mov ecx, dword [g_savedIsrSelector]
        mov edx, dword [g_savedIsrOffset]
        int 0x31
        mov dword [g_installedIsrIrq], 0xffffffff
RestoreUse16Done:
        pop es
        pop edi
        pop esi
        pop ebx
        leave
        ret

; The object of the original began a new record between 0x7371E and 0x738AD (docs/relink.md).
; RECORD: HST 0x00073728
; FUNCTION: HST 0x00073728
        global MssSaveEflagsAndDisable
; MssSaveEflagsAndDisable (0x73728) is the row after MssRestoreUse16Isr. It returns the
; EFLAGS in eax and clears the interrupt flag. p6C8C2 jumps to it (MssDisableInterrupts, 0x6CFF1).
MssSaveEflagsAndDisable:
        pushfd
        pop eax
        cli
        ret

; FUNCTION: HST 0x0007372C
        global MssRestoreEflags
MssRestoreEflags:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push dword [ebp + 8]
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        test byte [ebp + 5], 2
        cli
        je RestoreEflagsDone
        sti
RestoreEflagsDone:
        pop ebp
        popfd
        leave
        ret

; FUNCTION: HST 0x00073741
        global SwitchStackUnk
; Two routines, 0x73741 and 0x73777, each with its row and mark (they follow MssRestoreEflags). No caller is in the
; evidence. SwitchStackUnk stores ESP (at entry), EBP and SS at the pointers in arguments 4, 5 and 3,
; moves the stack to arguments 1 + 2 with bit 2 cleared, and jumps to the return address with the stack pointer
; set below that top. ResumeStackUnk loads SS from argument 1, ESP from argument 2 + 0x0C and EBP from argument 3,
; then jumps to the return address of its own call.
SwitchStackUnk:
        mov eax, dword [esp + 0x10]
        mov dword [eax], esp
        mov eax, dword [esp + 0x14]
        mov dword [eax], ebp
        mov eax, dword [esp + 0xc]
        mov [eax], ss
        mov eax, dword [esp + 4]
        add eax, dword [esp + 8]
        and eax, 0xfffffffb
        mov edx, dword [esp]
        add esp, 0x18
        db 0x2B, 0xEC                   ; sub ebp, esp
        mov ecx, ds
        mov ss, ecx
        db 0x8B, 0xE0                   ; mov esp, eax
        db 0x8B, 0xC5                   ; mov eax, ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        db 0x2B, 0xE0                   ; sub esp, eax
        sub esp, 0x14
        jmp edx

; FUNCTION: HST 0x00073777
        global ResumeStackUnk
ResumeStackUnk:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        mov ecx, dword [esp + 4]
        mov eax, dword [ebp + 8]
        mov edx, dword [ebp + 0xc]
        mov ebp, dword [ebp + 0x10]
        add edx, 0x18
        mov ss, eax
        db 0x8B, 0xE2                   ; mov esp, edx
        sub esp, 0xc
        jmp ecx

; FUNCTION: HST 0x00073793
        global MssCallDriver
MssCallDriver:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        add esp, -0x3c
        push ebx
        push esi
        push edi
        push ds
        push es
        call MssLockTimerCallbacks
        cld
        mov ecx, 0x32
        push ds
        pop es
        lea edi, [ebp - 0x3a]
        mov eax, 0
        push ecx
        and ecx, 3
        rep stosb
        pop ecx
        shr ecx, 2
        rep stosd
        mov word [ebp - 0x16], 0
        mov word [ebp - 0x18], 0
        pushfw
        pop ax
        mov word [ebp - 0x1a], ax
        mov eax, dword [ebp + 0xc]
        mov word [ebp - 0x1e], ax
        mov ebx, dword [ebp + 0x10]
        cmp ebx, 0
        je CallDriverNoIn
        mov cx, word [ebx + 4]
        mov dx, word [ebx + 6]
        mov si, word [ebx + 8]
        mov di, word [ebx + 0xa]
        mov word [ebp - 0x22], cx
        mov word [ebp - 0x26], dx
        mov word [ebp - 0x36], si
        mov word [ebp - 0x3a], di
CallDriverNoIn:
        mov ebx, dword [ebp + 8]
        mov ebx, dword [ebx + 8]
        movsx ebx, word [ebx + 0x32]
        mov word [ebp - 0x2a], bx
        mov eax, 0x300
        mov ebx, 0x66
        mov ecx, 0
        lea edi, [ebp - 0x3a]
        int 0x31
        mov ebx, dword [ebp + 0x14]
        cmp ebx, 0
        je CallDriverUnlock
        mov ax, word [ebp - 0x1e]
        mov cx, word [ebp - 0x22]
        mov dx, word [ebp - 0x26]
        mov si, word [ebp - 0x36]
        mov di, word [ebp - 0x3a]
        mov word [ebx], ax
        mov word [ebx + 4], cx
        mov word [ebx + 6], dx
        mov word [ebx + 8], si
        mov word [ebx + 0xa], di
        mov ax, word [ebp - 0x2a]
        mov word [ebx + 2], ax
CallDriverUnlock:
        movsx eax, word [ebp - 0x1e]
        push eax
        call MssUnlockTimerCallbacks
        pop eax
        pop es
        pop ds
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x0007386D
        global MssWaitRetraces
MssWaitRetraces:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push esi
        mov bx, 0x63
        push ds
        and ebx, 0xffff
        mov eax, 0x40
        o16 mov ds, ax
        mov eax, dword [ebx]
        pop ds
        db 0x8B, 0xD0                   ; mov edx, eax
        add edx, 6
        mov ecx, dword [ebp + 8]
        jecxz RetraceDone
RetraceWaitStart:
        in al, dx
        test eax, 8
        je RetraceWaitStart
RetraceWaitEnd:
        in al, dx
        test eax, 8
        jne RetraceWaitEnd
        loop RetraceWaitStart
RetraceDone:
        pop esi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x000738AA
        global MssReadInterruptDepth
MssReadInterruptDepth:
        push ebx
        push esi
        push esi
        mov eax, dword [g_timerInterruptDepth]
        pop esi
        pop esi
        pop ebx
        ret

; FUNCTION: HST 0x000738B6
        global MssAllocTimer
MssAllocTimer:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        call MssLockTimerCallbacks
        mov eax, 0
AllocSlotLoop:
        cmp dword [eax + g_timerState], 0
        je AllocSlotFound
        add eax, 4
        cmp eax, 0x3c
        jb AllocSlotLoop
        mov eax, 0xffffffff
        jmp AllocUnlock
AllocSlotFound:
        mov dword [eax + g_timerState], 1
        mov esi, dword [ebp + 8]
        mov dword [eax + g_timerCallbacks], esi
AllocUnlock:
        push eax
        call MssUnlockTimerCallbacks
        pop eax
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x000738FD
        global MssSetTimerUser
MssSetTimerUser:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        call MssLockTimerCallbacks
        mov ebx, dword [ebp + 8]
        cmp ebx, -1
        je SetUserUnlock
        mov eax, dword [ebp + 0xc]
        xchg dword [ebx + g_timerUserValues], eax
SetUserUnlock:
        push eax
        call MssUnlockTimerCallbacks
        pop eax
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x00073925
        global MssReleaseTimer
MssReleaseTimer:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        call MssLockTimerCallbacks
        mov eax, dword [ebp + 8]
        cmp eax, -1
        je ReleaseUnlock
        mov dword [eax + g_timerState], 0
ReleaseUnlock:
        call MssUnlockTimerCallbacks
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x0007394C
        global MssReleaseAllTimers
MssReleaseAllTimers:
        push ebx
        push esi
        push edi
        call MssLockTimerCallbacks
        mov esi, 0x38
ReleaseAllLoop:
        push esi
        call AIL_release_timer_handle
        add esp, 4
        sub esi, 4
        jge ReleaseAllLoop
        call MssUnlockTimerCallbacks
        pop edi
        pop esi
        pop ebx
        ret

; FUNCTION: HST 0x00073970
        global MssStartTimer
MssStartTimer:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        call MssLockTimerCallbacks
        mov ebx, dword [ebp + 8]
        cmp ebx, -1
        je StartUnlock
        cmp dword [ebx + g_timerState], 1
        jne StartUnlock
        mov dword [ebx + g_timerState], 2
StartUnlock:
        call MssUnlockTimerCallbacks
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x000739A0
        global MssStartAllTimers
MssStartAllTimers:
        push ebx
        push esi
        push edi
        call MssLockTimerCallbacks
        mov esi, 0x38
StartAllLoop:
        push esi
        call AIL_start_timer
        add esp, 4
        sub esi, 4
        jge StartAllLoop
        call MssUnlockTimerCallbacks
        pop edi
        pop esi
        pop ebx
        ret

; FUNCTION: HST 0x000739C4
        global MssStopTimer
MssStopTimer:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        call MssLockTimerCallbacks
        mov ebx, dword [ebp + 8]
        cmp ebx, -1
        je StopUnlock
        cmp dword [ebx + g_timerState], 2
        jne StopUnlock
        mov dword [ebx + g_timerState], 1
StopUnlock:
        call MssUnlockTimerCallbacks
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x000739F4
        global MssStopAllTimers
MssStopAllTimers:
        push ebx
        push esi
        push edi
        call MssLockTimerCallbacks
        mov esi, 0x38
StopAllLoop:
        push esi
        call AIL_stop_timer
        add esp, 4
        sub esi, 4
        jge StopAllLoop
        call MssUnlockTimerCallbacks
        pop edi
        pop esi
        pop ebx
        ret

; FUNCTION: HST 0x00073A18
        global MssSetTimerPeriod
MssSetTimerPeriod:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        call MssLockTimerCallbacks
        mov ebx, dword [ebp + 8]
        mov eax, dword [ebp + 0xc]
        mov dword [ebx + g_timerPeriodUs], eax
        mov dword [ebx + g_timerElapsedUs], 0
        call MssUpdateTimerInterval
        call MssUnlockTimerCallbacks
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x00073A48
        global MssSetTimerFrequency
MssSetTimerFrequency:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        call MssLockTimerCallbacks
        mov edx, 0
        mov eax, 0xf4240
        mov ebx, dword [ebp + 0xc]
        div ebx
        push eax
        push dword [ebp + 8]
        call AIL_set_timer_period
        add esp, 8
        call MssUnlockTimerCallbacks
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x00073A78
        global MssSetTimerDivisor
MssSetTimerDivisor:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        call MssLockTimerCallbacks
        cmp dword [ebp + 0xc], 0
        jne DivisorNonZero
        mov eax, 0xd68d
        jmp DivisorPeriod
DivisorNonZero:
        mov eax, 0x2710
        mov edx, 0
        mov ebx, 0x2e9c
        mul dword [ebp + 0xc]
        div ebx
DivisorPeriod:
        push eax
        push dword [ebp + 8]
        call AIL_set_timer_period
        add esp, 8
        call MssUnlockTimerCallbacks
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x00073ABA
        global MssGetPitDivisor
MssGetPitDivisor:
        push ebx
        push esi
        push edi
        mov eax, dword [g_pitDivisor]
        pop edi
        pop esi
        pop ebx
        ret

; FUNCTION: HST 0x00073AC6
        global MssLockTimerMemory
MssLockTimerMemory:
        push g_driverTimerBusy
        push g_timerCallbacks
        call MssLockLinearRange
        add esp, 8
        push MssLockTimerMemory
        push MssIncTimerLockCount
        call MssLockLinearRange
        add esp, 8
        ret

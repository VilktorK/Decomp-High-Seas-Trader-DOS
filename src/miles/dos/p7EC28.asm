; p7EC28.asm: the mixer of the Miles library (unit m7CF20), NASM, 32-bit flat code.
;
; The original is hand-written, so it is written here in assembly: Watcom 9.5 has no assembler.
; The four routines are __cdecl: the arguments are on the stack and the caller removes them. MssLockMixerMemory
; takes no arguments and saves ebx, esi, edi, ds and es only, so it is __cdecl too (it saves neither ecx nor edx).
;
; Routines and what they take:
;   MssMixSample(sample)              sets g_mixFlags, the rate steps and g_samplePos from the sample and its DIG
;                                     driver, mixes the sample into the build buffer of the driver, and calls the
;                                     sample's start-of-buffer, end-of-buffer and end-of-sample callbacks when set
;   MssOutputBuildBuffer(dig, slot)   sets g_mixFlags from the driver and calls the output routine that the table
;                                     holds for them; it writes DMA block slot (0 or 1) from the build buffer
;   MssClearBuildBuffer(dig)          zeroes dig->mixBufferBytes bytes at dig->mixBuffer
;   MssLockMixerMemory()              locks g_mixFlags up to g_mixStateEndUnk, then MssMixRoutineTable up to this code
;
; Register-to-register moves and ALU operations are written as db with the instruction in a comment: Watcom codes
; them with the load form (8B, 03, 2B, 3B), NASM picks the store form (89, 01, 29, 39) for the same operands.
; Absolute stores of eax and the other moves that NASM codes the same way are written as the instruction.
;
; The mix routines of MssMixRoutineTable (entries 128 and up) take esi (source position), edi (build position),
; edx (gain table), ecx (0x80000000), ebx and eax (0) and ebp (the flags); MssMixSample reads esi and edi back after
; the call, so the routines leave them at the next place. The output routines (entries 0 to 127) take esi (build
; buffer), edi (DMA block), ebx (the second channel's block when flag 0x8 is set, else the driver), ecx (frames
; per block) and eax (the flags).

        segment _DATA public align=4 class=DATA use32
        group DGROUP _DATA

        ; GLOBAL: HST 0x00098B30
        global g_mixFlags
g_mixFlags: dd 0
        ; GLOBAL: HST 0x00098B34
        global g_samplePos
g_samplePos: dd 0
        ; GLOBAL: HST 0x00098B38
        global g_mixSourceEnd
g_mixSourceEnd: dd 0
        ; GLOBAL: HST 0x00098B3C
        global g_buildBufferStart
g_buildBufferStart: dd 0
        ; GLOBAL: HST 0x00098B40
        global g_mixBufferEnd
g_mixBufferEnd: dd 0
        ; GLOBAL: HST 0x00098B44
        global g_mixFracStep
g_mixFracStep: dd 0
        ; GLOBAL: HST 0x00098B48
        global g_mixSourceStep
g_mixSourceStep: dd 0
        ; GLOBAL: HST 0x00098B4C
        global g_stepIntPlusOneUnk
g_stepIntPlusOneUnk: dd 0
        ; GLOBAL: HST 0x00098B50
        global g_mixStateEndUnk
g_mixStateEndUnk:

RATE_TOLERANCE  equ 6 * 4               ; g_rateTolerance of miles.h, in g_preferences

        segment _TEXT public align=1 class=CODE use32

        ; GLOBAL: HST 0x000BCA64
        extern g_preferences
        ; GLOBAL: HST 0x0007CF20
        extern MssMixRoutineTable
        ; GLOBAL: HST 0x00010172
        extern MssLockLinearRange

; FUNCTION: HST 0x0007EC28
        global MssMixSample
MssMixSample:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        push ds
        push es
        mov ecx, [ebp + 8]              ; the sample
        mov edi, [ecx]                  ; sample->dig
        mov eax, 0
        cmp dword [edi + 0x18], 2       ; dig->mode 2 or 3: bit 0x1
        je MixDigModeBit
        cmp dword [edi + 0x18], 3
        jne MixFormatTest
MixDigModeBit:
        or eax, 1
MixFormatTest:
        cmp dword [ecx + 0x34], 2       ; sample->format 2 or 3: bit 0x2, and 0x4 when sample->flags has 2
        je MixFormatBit
        cmp dword [ecx + 0x34], 3
        jne MixFormatOneTest
MixFormatBit:
        or eax, 2
        test dword [ecx + 0x38], 2
        je MixFormatOneTest
        or eax, 4
MixFormatOneTest:
        cmp dword [ecx + 0x34], 1       ; sample->format 1 or 3: bit 0x8
        je MixFormatOneBit
        cmp dword [ecx + 0x34], 3
        jne MixGainTest
MixFormatOneBit:
        or eax, 8
MixGainTest:
        cmp dword [ecx + 0x40], 0x7f    ; volume not 127, or pan not 64: bit 0x40
        jne MixGainBit
        cmp dword [ecx + 0x44], 0x40
        je MixDefaultGain
MixGainBit:
        or eax, 0x40
        jmp MixStoreFlags
MixDefaultGain:
        test dword [ecx + 0x38], 1      ; default gain and sample->flags has 1: bit 0x10
        je MixStoreFlags
        or eax, 0x10
MixStoreFlags:
        mov [g_mixFlags], eax
        mov eax, 0
        mov edx, [ecx + 0x3c]           ; sample->playbackRate, taken as 1 when not positive
        cmp edx, 0
        jg MixRateReady
        mov edx, 1
MixRateReady:
        mov ebx, [edi + 0x14]           ; dig->rate, shifted to 16.16
        shl ebx, 0x10
        div ebx                         ; (playbackRate << 32) / (rate << 16): the step in 16.16
        db 0x8B, 0xD0                   ; mov edx, eax
        sub edx, 0x10000
        jg MixRateMagnitude
        neg edx                         ; the distance of the step from 1.0
MixRateMagnitude:
        cmp edx, [g_preferences + RATE_TOLERANCE]
        jbe MixBuildSetup               ; within the tolerance: the sample is not resampled
        db 0x8B, 0xD8                   ; mov ebx, eax
        shr ebx, 0x10                   ; the integer part of the step
        shl eax, 0x10                   ; the fraction part
        mov [g_mixFracStep], eax
        db 0x8B, 0xC3                   ; mov eax, ebx
        inc ebx
        test dword [g_mixFlags], 2
        je MixStepFlag8
        shl eax, 1
        shl ebx, 1
MixStepFlag8:
        test dword [g_mixFlags], 8
        je MixStepStore
        shl eax, 1
        shl ebx, 1
MixStepStore:
        mov [g_mixSourceStep], eax
        mov [g_stepIntPlusOneUnk], ebx
        or dword [g_mixFlags], 0x20     ; resampling
MixBuildSetup:
        mov eax, [edi + 0x50]           ; dig->mixBuffer
        mov [g_buildBufferStart], eax
        add eax, [edi + 0x4c]           ; + dig->mixBufferBytes: the end, in bytes
        mov [g_mixBufferEnd], eax
        mov edi, [g_buildBufferStart]
MixSampleLoop:
        mov ebx, [ecx + 0x28]           ; sample->currentBuffer
        mov eax, [ecx + ebx*4 + 8]      ; sample->bufferAddress[currentBuffer]
        add eax, [ecx + ebx*4 + 0x18]   ; + bufferPosition
        mov [g_samplePos], eax
        mov eax, [ecx + ebx*4 + 8]
        add eax, [ecx + ebx*4 + 0x10]   ; + bufferLength: the end of the buffer
        mov [g_mixSourceEnd], eax
        cmp dword [ecx + 0x848], 0      ; start-of-buffer callback
        jne MixCallSobCallback
MixRunRoutine:
        mov esi, [g_samplePos]
        lea edx, [ecx + 0x48]           ; sample->leftGain
        mov eax, 0
        mov ebx, 0
        mov ecx, 0x80000000
        push ebp
        mov ebp, [g_mixFlags]
        call dword [ebp*4 + MssMixRoutineTable + 0x200]     ; entry 128 + flags
        pop ebp
        mov ecx, [ebp + 8]
        mov ebx, [ecx + 0x28]
        db 0x8B, 0xC6                   ; mov eax, esi
        sub eax, [ecx + ebx*4 + 8]
        mov [ecx + ebx*4 + 0x18], eax   ; bufferPosition = the source position - bufferAddress
        cmp esi, [g_mixSourceEnd]
        jb MixEpilogue
        cmp dword [ecx + 0x84c], 0      ; end-of-buffer callback
        jne MixCallEobCallback
MixLoopCount:
        cmp dword [ecx + 0x30], 0       ; sample->loopCount 0: loop forever
        je MixRestartBuffer
        cmp dword [ecx + 0x30], 1
        je MixSwitchBuffer
        dec dword [ecx + 0x30]
MixRestartBuffer:
        mov ebx, [ecx + 0x28]
        mov dword [ecx + ebx*4 + 0x18], 0
        cmp edi, [g_mixBufferEnd]
        jb MixSampleLoop
        jmp MixEpilogue
MixSwitchBuffer:
        mov ebx, [ecx + 0x28]
        xor ebx, 1                      ; the other buffer
        cmp dword [ecx + ebx*4 + 0x20], 0
        jne MixFinishSample
        cmp dword [ecx + ebx*4 + 0x10], 0
        je MixEpilogue
        cmp dword [ecx + ebx*4 + 0x18], 0
        jne MixEpilogue
        mov [ecx + 0x28], ebx
        jmp MixRestartBuffer
MixFinishSample:
        mov dword [ecx + 4], 2          ; sample->state = 2
        cmp dword [ecx + 0x850], 0      ; end-of-sample callback
        jne MixCallEosCallback
MixEpilogue:
        pop es
        pop ds
        pop edi
        pop esi
        pop ebx
        leave
        ret
MixCallEosCallback:
        push ecx
        db 0x8B, 0xF4                   ; mov esi, esp
        db 0x8B, 0xC1                   ; mov eax, ecx
        push eax
        call dword [ecx + 0x850]        ; end-of-sample callback (sample)
        db 0x8B, 0xE6                   ; mov esp, esi
        pop ecx
        jmp MixEpilogue
MixCallSobCallback:
        push ecx
        db 0x8B, 0xF4                   ; mov esi, esp
        db 0x8B, 0xC1                   ; mov eax, ecx
        push eax
        call dword [ecx + 0x848]        ; start-of-buffer callback (sample)
        db 0x8B, 0xE6                   ; mov esp, esi
        pop ecx
        jmp MixRunRoutine
MixCallEobCallback:
        push ecx
        db 0x8B, 0xF4                   ; mov esi, esp
        db 0x8B, 0xC1                   ; mov eax, ecx
        push eax
        call dword [ecx + 0x84c]        ; end-of-buffer callback (sample)
        db 0x8B, 0xE6                   ; mov esp, esi
        pop ecx
        jmp MixLoopCount

; FUNCTION: HST 0x0007EE29
        global MssOutputBuildBuffer
MssOutputBuildBuffer:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        push ds
        push es
        mov ebx, [ebp + 8]              ; dig
        mov eax, [ebx + 0x1c]           ; dig->flags
        and eax, 0xf
        cmp dword [ebx + 0x18], 2       ; dig->mode 2 or 3: stereo, bit 0x10
        je OutStereoBit
        cmp dword [ebx + 0x18], 3
        jne OutSixteenTest
OutStereoBit:
        or eax, 0x10
OutSixteenTest:
        cmp dword [ebx + 0x18], 1       ; dig->mode 1 or 3: 16-bit, bit 0x20
        je OutSixteenBit
        cmp dword [ebx + 0x18], 3
        jne OutCountTest
OutSixteenBit:
        or eax, 0x20
OutCountTest:
        cmp dword [ebx + 0x64], 0       ; dig->playingCount: bit 0x40
        je OutStoreFlags
        or eax, 0x40
OutStoreFlags:
        mov [g_mixFlags], eax
        mov esi, [ebx + 0x50]           ; dig->mixBuffer
        mov ecx, [ebx + 0x48]           ; dig->framesPerBlock
        test dword [ebx + 0x1c], 0x20
        jne OutHalfBlockPath
        mov eax, [ebp + 0xc]            ; slot
        mov edi, [ebx + eax*4 + 0x2c]   ; dig->blockAddress[slot]
        test dword [ebx + 0x1c], 8
        je OutCallRoutine
        mov eax, [ebx + 0x10]           ; dig->blockSize
        shr eax, 1
        lea ebx, [eax + edi]            ; the second channel: half a block on
        jmp OutCallRoutine
OutHalfBlockPath:
        or dword [g_mixFlags], 8
        mov eax, [ebx + 0x10]           ; dig->blockSize
        mov edi, [ebx + 0x2c]           ; dig->blockAddress[0]
        lea ebx, [eax + edi]
        shr eax, 1
        mul dword [ebp + 0xc]           ; slot * (blockSize / 2)
        db 0x03, 0xF8                   ; add edi, eax
        db 0x03, 0xD8                   ; add ebx, eax
OutCallRoutine:
        mov eax, [g_mixFlags]
        call dword [eax*4 + MssMixRoutineTable]     ; output entry of the flags
        pop es
        pop ds
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x0007EEBB
        global MssClearBuildBuffer
MssClearBuildBuffer:
        push ebp
        db 0x8B, 0xEC                   ; mov ebp, esp
        push ebx
        push esi
        push edi
        push ds
        push es
        cld
        push ds
        pop es
        mov ebx, [ebp + 8]              ; dig
        mov edi, [ebx + 0x50]           ; dig->mixBuffer
        mov ecx, [ebx + 0x4c]           ; dig->mixBufferBytes
        mov eax, 0
        push ecx
        and ecx, 3
        rep stosb
        pop ecx
        shr ecx, 2
        rep stosd
        pop es
        pop ds
        pop edi
        pop esi
        pop ebx
        leave
        ret

; FUNCTION: HST 0x0007EEE7
        global MssLockMixerMemory
MssLockMixerMemory:
        push ebx
        push esi
        push edi
        push ds
        push es
        push dword g_mixStateEndUnk
        push dword g_mixFlags
        call MssLockLinearRange         ; the mixer state, g_mixFlags up to g_mixStateEndUnk
        add esp, 8
        push dword MssLockMixerMemory
        push dword MssMixRoutineTable
        call MssLockLinearRange         ; the routine table up to this routine
        add esp, 8
        pop es
        pop ds
        pop edi
        pop esi
        pop ebx
        ret

        segment _TEXT public align=1 class=CODE use32
        extern MssRestoreInterrupts
        ; GLOBAL: HST 0x00097EEE
        extern g_disableDepthUnk
; FUNCTION: HST 0x000730F4
        global MssDisableInterrupts
MssDisableInterrupts:
        push ebx
        push esi
        push edi
        inc dword [g_disableDepthUnk]
        pop edi
        pop esi
        pop ebx
        ret

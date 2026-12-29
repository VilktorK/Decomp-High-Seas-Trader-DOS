; The hook of tools/trace.py: WCC386.EXE 9.5b lists what it sorts on its error output. Written for this project.
bits 32
org 0x4C0000
; entry of ShellSort: eax = array, edx = length, ebx = compare function
    jmp near hook
    jmp near placed
hook:
    pushad
    cmp ebx, 0x43ce14          ; names by savings, before register allocation
    je .names
    cmp ebx, 0x44d668          ; names by size, before the stack slots
    je .names
    cmp ebx, 0x4539fd          ; conflicts by savings, order of service
    je .conflicts
    jmp .done
.names:
    mov esi, eax               ; array
    mov edi, edx               ; length
    call head
.n1:
    test edi, edi
    jz .done
    mov eax, [esi]
    mov ecx, 0x40
    call out
    mov eax, [esi]             ; the savings of its conflict, or zeros
    mov eax, [eax + 0xc]
    test eax, eax
    jnz .n2
    mov eax, zeros
.n2:
    mov ecx, 0x40
    call out
    add esi, 4
    dec edi
    jmp .n1
.conflicts:
    mov esi, eax
    mov edi, edx
    call head
.c1:
    test edi, edi
    jz .done
    mov eax, [esi]
    mov eax, [eax + 8]
    mov ecx, 0x40
    call out
    mov eax, [esi]
    mov ecx, 0x40
    call out
    add esi, 4
    dec edi
    jmp .c1
.done:
    popad
    push ecx
    push esi
    push edi
    push ebp
    mov ebp, esp
    jmp 0x44c477
; end of the loop that gives the stack slots: the list of names in its sorted order, each with its location
placed:
    cmp edx, [0x49203c]        ; the last name of this round
    jne near back
    pushad
    xor edi, edi
    mov esi, [0x4920be]        ; the first name
.count:
    cmp esi, [0x49203c]
    je .counted
    inc edi
    mov esi, [esi]
    jmp .count
.counted:
    mov ebx, 1
    call head
    mov esi, [0x4920be]
.p1:
    test edi, edi
    jz .p2
    mov eax, esi
    mov ecx, 0x40
    call out
    mov eax, zeros
    mov ecx, 0x40
    call out
    mov esi, [esi]
    dec edi
    jmp .p1
.p2:
    popad
    pop edx
    pop ecx
    pop ebx
    ret
back:
    jmp 0x44d641
head:                          ; magic, compare function, length
    mov dword [record], 0x54524f53
    mov [record + 4], ebx
    mov [record + 8], edi
    mov eax, record
    mov ecx, 12
out:                           ; eax = address, ecx = bytes
    pushad
    push 0
    push written
    push ecx
    push eax
    push -12
    call [0x4a00f0]            ; GetStdHandle
    push eax
    call [0x4a0118]            ; WriteFile(handle, buffer, bytes, written, NULL)
    popad
    ret
align 4
record: times 4 dd 0
written: dd 0
zeros: times 64 db 0

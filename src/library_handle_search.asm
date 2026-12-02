bits 32
org 0x8a22e

%define loc_8ab3e 0x8ab3e

    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x10
    push eax
    mov edx, dword [0x14d44]
    mov ebx, dword [edx + 0x50]
    mov dword [ebp - 0x18], 3
    cmp word [edx + 0xc], 0
    jne short loc_8a260
    mov edi, edx
    call dword [edi + 0x44]
    test ax, ax
    jne short loc_8a274
    jmp near loc_8a3c7
loc_8a260:
    cmp word [edx + 0xc], 8
    jne short loc_8a274
    mov dword [edx + 0x54], ebx
loc_8a26a:
    mov eax, 1
    jmp near loc_8a3c7
loc_8a274:
    cmp word [ebx + 4], 0
    jne short loc_8a291
    mov eax, dword [0x14d44]
    mov word [eax + 0xc], 8
    mov word [eax + 0x18], 0xfffe
    mov dword [eax + 0x54], ebx
    jmp short loc_8a26a
loc_8a291:
    mov dword [ebp - 0x20], 0
    mov eax, dword [0x14d44]
    mov word [eax + 0xc], 4
loc_8a2a3:
    test byte [ebx + 6], 4
    je short loc_8a2b0
    mov dword [ebp - 0x18], 2
loc_8a2b0:
    mov ax, word [ebx + 4]
    mov dword [ebp - 0x1c], eax
    cwde
    movsx edi, word [ebp - 0x18]
    cdq
    idiv edi
    sar eax, 1
    imul eax, edi
    mov ecx, eax
    mov edi, dword [0x14d44]
    cwde
    shl eax, 2
    lea edx, [ebx + 0xc]
    add edx, eax
    mov eax, dword [ebp - 0x28]
    call dword [edi + 0x44]
    mov edi, eax
    test ax, ax
    jne short loc_8a2e6
loc_8a2e2:
    mov esi, ecx
    jmp short loc_8a305
loc_8a2e6:
    jge short loc_8a2f4
    mov esi, dword [ebp - 0x18]
    neg esi
    mov dword [ebp - 0x1c], ecx
    xor ecx, ecx
    jmp short loc_8a2f9
loc_8a2f4:
    mov esi, ecx
    add ecx, dword [ebp - 0x18]
loc_8a2f9:
    lea eax, [ebx + 0xc]
    mov dword [ebp - 0x24], eax
loc_8a2ff:
    cmp cx, word [ebp - 0x1c]
    jl short loc_8a347
loc_8a305:
    movsx eax, word [ebp - 0x20]
    imul edx, eax, 6
    mov eax, dword [0x14d44]
    mov word [edx + eax + 0x18], si
    test di, di
    jne short loc_8a373
    mov word [eax + 0xc], di
    movsx edx, si
    shl edx, 2
    add edx, ebx
    mov ecx, dword [edx + 0xc]
    mov dword [eax], ecx
    mov ecx, dword [edx + 0x10]
    mov dword [eax + 4], ecx
    test byte [ebx + 6], 4
    jne near loc_8a3b6
    mov edx, dword [edx + 0x14]
    mov dword [eax + 8], edx
    jmp near loc_8a3b6
loc_8a347:
    mov edi, dword [0x14d44]
    movsx eax, cx
    shl eax, 2
    mov edx, dword [ebp - 0x24]
    add edx, eax
    mov eax, dword [ebp - 0x28]
    call dword [edi + 0x44]
    mov edi, eax
    test ax, ax
    jg short loc_8a36c
    jne short loc_8a305
    jmp near loc_8a2e2
loc_8a36c:
    mov esi, ecx
    add ecx, dword [ebp - 0x18]
    jmp short loc_8a2ff
loc_8a373:
    test byte [ebx + 6], 4
    je short loc_8a39c
    test si, si
    jl short loc_8a3b6
    cmp si, word [ebx + 4]
    jge short loc_8a3b6
    mov word [eax + 0xc], 0
    movsx edx, si
    mov ecx, dword [ebx + edx*4 + 0xc]
    mov dword [eax], ecx
    mov edx, dword [ebx + edx*4 + 0x10]
    mov dword [eax + 4], edx
    jmp short loc_8a3b6
loc_8a39c:
    movsx eax, si
    mov edx, dword [ebx + eax*4 + 0x14]
    inc dword [ebp - 0x20]
    movsx eax, word [ebp - 0x20]
    call loc_8ab3e
    mov ebx, eax
    jmp near loc_8a2a3
loc_8a3b6:
    mov eax, dword [0x14d44]
    mov edx, dword [ebp - 0x20]
    mov word [eax + 0x12], dx
    mov dword [eax + 0x54], ebx
    mov eax, edi
loc_8a3c7:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

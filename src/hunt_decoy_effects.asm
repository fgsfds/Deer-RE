bits 32
org 0x59b6f

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define ROTATE_SPRITE 0x47f83
%define HITSCAN 0x414ef
%define INSERT_SPRITE 0x40d50
%define CHANGE_SPRITE_SECT 0x410f9

    nop
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push esi
    mov esi, eax
    movsx ebx, dx
    mov eax, ebx
    imul ebx, ebx, strict dword 0x623
    mov edx, 0x518c
    mov ecx, 0x8be10
    call 0x51408
    add ecx, ebx
    mov edx, 0x51ac
    mov eax, ecx
    movsx ebx, si
    call 0x5144c
    mov eax, ebx
    lea esi, [ebx*4]
    sub esi, ebx
    mov edx, 0x51cc
    shl esi, 2
    call 0x513b8
    sub esi, ebx
    mov eax, 0x191368
    shl esi, 2
    mov edx, 0x51ec
    add eax, esi
    call 0x513e4
    cmp word [esi + 0x191382], 0x32b
    jne short loc_59c11
    cmp word [esi + 0x191376], 0x1ba1
    je short loc_59c11
    mov eax, ebx
    call 0x40ecd
    mov edx, dword [0xaba4]
    inc edx
    mov eax, 0x40
    mov dword [0xaba4], edx
    call 0x59304
    mov eax, 0x93
    mov edx, ecx
    call 0x14e68
loc_59c11:
    lea esp, [ebp - 0xc]
    pop esi
    pop ecx
    pop ebx
    pop ebp
    ret
    times 7 db 0    ; Alignment
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    mov di, word [0x217fce]
    xor esi, esi
    xor eax, eax
    xor edx, edx
    mov word [0x18060e], si
    mov word [0x184e0e], si
    jmp short loc_59c6f
loc_59c45:
    mov ecx, 0x100
    mov bx, word [edx + 0x20a080]
    mov word [edx + 0x20a08e], cx
    cmp bx, 0x1b93
    jne short loc_59c6b
    movsx ecx, si
    inc esi
    mov word [nosplit ecx*2 + 0x21e990], ax
loc_59c6b:
    add edx, 0x28
    inc eax
loc_59c6f:
    movsx ebx, di
    cmp eax, ebx
    jl short loc_59c45
    xor eax, eax
loc_59c78:
    mov byte [eax + 0x21e350], al
    inc eax
    cmp eax, strict dword 0x100
    jl short loc_59c78
    push byte 1
    mov ecx, 0xa
    mov edx, 0x21e350
    mov eax, 2
    mov word [0x21ea18], si
    push byte 0x18
    mov ebx, ecx
    mov word [0x217fce], di
    call 0x4a387
    mov si, word [0x21ea18]
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    push esi
    push edi
    sub esp, 0x30
    mov dword [ebp - 0x28], eax
    mov dword [ebp - 0x2c], edx
    mov dword [ebp - 0x38], ebx
    mov word [ebp - 0xc], cx
    mov al, byte [0x169d5a]
    and al, 8
    test al, al
    jbe near loc_59f73
    xor edx, edx
    mov dword [ebp - 0x30], edx
    mov edx, dword [0x21ea16]
    sar edx, 0x10
    dec edx
    mov esi, 0x7fffffff
    test edx, edx
    jl short loc_59d6a
    lea ecx, [nosplit edx*2]
loc_59d03:
    mov eax, dword [ecx + 0x21e98e]
    sar eax, 0x10
    imul eax, eax, 0x28
    mov eax, dword [eax + 0x20a066]
    sar eax, 0x10
    shl eax, 5
    mov edi, dword [ebp - 0x28]
    mov eax, dword [eax + 0x1be568]
    sub eax, edi
    test eax, eax
    jns short loc_59d2c
    neg eax
loc_59d2c:
    mov ebx, eax
    mov eax, dword [ecx + 0x21e98e]
    sar eax, 0x10
    imul eax, eax, 0x28
    mov eax, dword [eax + 0x20a066]
    sar eax, 0x10
    shl eax, 5
    mov edi, dword [ebp - 0x2c]
    mov eax, dword [eax + 0x1be56c]
    sub eax, edi
    test eax, eax
    jns short loc_59d57
    neg eax
loc_59d57:
    add eax, ebx
    cmp eax, esi
    jge short loc_59d62
    mov esi, eax
    mov dword [ebp - 0x30], edx
loc_59d62:
    dec edx
    sub ecx, 2
    test edx, edx
    jge short loc_59d03
loc_59d6a:
    mov edx, dword [ebp - 0x30]
    mov edi, dword [ebp - 0xe]
    mov edx, dword [nosplit edx*2 + 0x21e98e]
    mov eax, 0xc9
    sar edx, 0x10
    sar edi, 0x10
    push edx
    sub eax, edi
    mov esi, dword [ebp + 6]
    push eax
    lea eax, [edx*4]
    mov ecx, dword [ebp - 0x38]
    add eax, edx
    sar esi, 0x10
    mov ebx, dword [nosplit eax*8 + 0x20a070]
    mov edx, dword [ebp - 0x2c]
    add ebx, ebx
    mov eax, dword [ebp - 0x28]
    sub ebx, ecx
    mov ecx, esi
    call 0x336b2
    mov ecx, dword [ebp + 0xc]
    mov edx, dword [ebp - 0x2c]
    mov eax, dword [ebp - 0x28]
    mov ebx, esi
    call 0x1675c
    call 0x3b895
    mov ecx, 0x140
    mov eax, dword [0x215c8c]
    mov edx, dword [0x215c90]
    mov ebx, dword [0x215c88]
    sub eax, edx
    mov esi, dword [0x215c84]
    mov edx, eax
    lea eax, [edi - 0x64]
    add ebx, esi
    imul edx
    idiv ecx
    mov edx, dword [0x215c88]
    sar ebx, 1
    mov dword [ebp - 0x20], edx
    mov edx, dword [0x215c84]
    add eax, ebx
    mov dword [ebp - 0x18], edx
    mov edx, dword [ebp - 0x20]
    mov ebx, dword [ebp - 0x18]
    cmp edx, ebx
    jge near loc_59f6c
    mov edx, eax
    mov eax, dword [ebp - 0x20]
    neg edx
    add eax, edx
    lea edi, [ebx*4]
    mov dword [ebp - 0x1c], eax
    mov eax, dword [ebp - 0x20]
    add edx, ebx
    shl eax, 2
    mov dword [ebp - 0x34], edx
    mov dword [ebp - 0x24], eax
loc_59e33:
    mov edx, dword [ebp - 0x24]
    mov esi, dword [0x215c4c]
    mov eax, dword [0x190f70]
    mov ebx, dword [edi + 0x215ca0]
    mov dword [ebp - 0x14], eax
    mov ecx, dword [edx + 0x215ca0]
    mov eax, dword [ebp - 0x1c]
    add esi, ecx
    mov ecx, dword [0x215c4c]
    test eax, eax
    jns short loc_59e61
    neg eax
loc_59e61:
    sar eax, 2
    add ecx, ebx
    cmp eax, 0x1f
    jge short loc_59e79
    mov eax, dword [ebp - 0x1c]
    test eax, eax
    jns short loc_59e74
    neg eax
loc_59e74:
    sar eax, 2
    jmp short loc_59e7e
loc_59e79:
    mov eax, 0x1f
loc_59e7e:
    mov edx, dword [ebp - 0x14]
    shl eax, 8
    add edx, eax
    mov eax, dword [0x190f70]
    mov dword [ebp - 0x10], eax
    mov eax, dword [ebp - 0x34]
    test eax, eax
    jns short loc_59e97
    neg eax
loc_59e97:
    sar eax, 2
    mov dword [ebp - 0x14], edx
    cmp eax, 0x1f
    jge short loc_59eb0
    mov eax, dword [ebp - 0x34]
    test eax, eax
    jns short loc_59eab
    neg eax
loc_59eab:
    sar eax, 2
    jmp short loc_59eb5
loc_59eb0:
    mov eax, 0x1f
loc_59eb5:
    mov ebx, dword [ebp - 0x10]
    shl eax, 8
    mov edx, dword [0x216f64]
    add ebx, eax
    mov eax, dword [ebp - 0x18]
    mov dword [ebp - 0x10], ebx
    mov ebx, dword [0x216f64]
    add eax, edx
    mov edx, dword [ebp - 0x18]
    sub edx, ebx
    shl eax, 7
    shl edx, 8
    and eax, strict dword 0x7ff
    and edx, strict dword 0x7ff
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    sar eax, 0x10
    sar edx, 0x10
    add eax, edx
    sar eax, 0xe
    mov ebx, dword [0x215c90]
    add ecx, eax
    cmp ebx, dword [0x215c8c]
    jg short loc_59f3c
    lea eax, [ebx + ecx]
    lea edx, [ebx + esi]
loc_59f16:
    movzx esi, byte [eax]
    add esi, dword [ebp - 0x14]
    mov cl, byte [edx]
    mov ch, byte [esi]
    movzx esi, cl
    mov byte [edx], ch
    mov ecx, dword [ebp - 0x10]
    inc eax
    add esi, ecx
    inc edx
    inc ebx
    mov cl, byte [esi]
    mov esi, dword [0x215c8c]
    mov byte [eax - 1], cl
    cmp ebx, esi
    jle short loc_59f16
loc_59f3c:
    mov eax, dword [ebp - 0x1c]
    mov edx, dword [ebp - 0x24]
    mov ebx, dword [ebp - 0x20]
    mov ecx, dword [ebp - 0x34]
    mov esi, dword [ebp - 0x18]
    sub edi, 4
    inc eax
    add edx, 4
    inc ebx
    dec ecx
    dec esi
    mov dword [ebp - 0x1c], eax
    mov dword [ebp - 0x24], edx
    mov dword [ebp - 0x20], ebx
    mov dword [ebp - 0x34], ecx
    mov dword [ebp - 0x18], esi
    cmp ebx, esi
    jl near loc_59e33
loc_59f6c:
    and byte [0x169d5a], 0xf7
loc_59f73:
    lea esp, [ebp - 8]
    pop edi
    pop esi
    pop ebp
    ret 8
    times 4 db 0    ; Alignment

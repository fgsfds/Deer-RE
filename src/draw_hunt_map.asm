bits 32
org 0x57b36

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define ROTATE_SPRITE 0x47f83
%define HITSCAN 0x414ef
%define INSERT_SPRITE 0x40d50
%define CHANGE_SPRITE_SECT 0x410f9

    db 0x8b, 0xc0            ; mov eax, eax alignment
    push ebp
    mov ebp, esp
    push esi
    push edi
    sub esp, 0x6c
    mov dword [ebp - 0x5c], eax
    mov dword [ebp - 0x60], edx
    cmp dword [0xaaec], 0
    je near loc_57f9c
    movsx eax, cx
    mov edx, eax
    neg edx
    and edx, strict dword 0x7ff
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    sar edx, 0x10
    imul edx, ebx
    mov dword [ebp - 0x28], edx
    mov edx, 0x600
    sub edx, eax
    mov eax, edx
    and eax, strict dword 0x7ff
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    sar eax, 0x10
    imul eax, ebx
    mov edx, dword [0x216f6c]
    mov dword [ebp - 0x24], eax
    mov eax, dword [ebp - 0x28]
    imul edx
    shrd eax, edx, 0x10
    mov edx, dword [0x216f6c]
    mov dword [ebp - 0x2c], eax
    mov eax, dword [ebp - 0x24]
    imul edx
    shrd eax, edx, 0x10
    mov ebx, dword [0x215c90]
    mov dword [ebp - 0x30], eax
    mov eax, dword [0x215c8c]
    sub eax, ebx
    mov ecx, dword [0x215c88]
    mov dword [ebp - 0x58], eax
    mov eax, dword [0x215c84]
    sub eax, ecx
    xor edi, edi
    mov dword [ebp - 0x54], eax
    mov eax, dword [ebp - 0x58]
    mov dword [ebp - 0x48], edi
    shl eax, 0xb
    mov dword [ebp - 0x4c], edi
    mov dword [ebp - 0x38], eax
    mov eax, dword [ebp - 0x54]
    mov dword [ebp - 0x44], edi
    shl eax, 0xb
    mov dword [ebp - 0x40], edi
    mov dword [ebp - 0x34], eax
    jmp near loc_57da2
loc_57bf7:
    mov eax, dword [ebp - 0x40]
    mov edx, dword [ebp - 0x40]
    mov eax, dword [eax + 0x20a066]
    mov edx, dword [edx + 0x20a068]
    sar eax, 0x10
    sar edx, 0x10
    mov edi, 0xffffffff
    lea ebx, [eax + edx]
    mov dword [ebp - 0x14], edi
    mov dword [ebp - 0x70], ebx
    mov edx, eax
    mov ebx, 0x1be568
    shl edx, 5
    mov dword [ebp - 0x10], eax
    add ebx, edx
    mov edx, dword [ebp - 0x70]
    mov dword [ebp - 0xc], ebx
    cmp eax, edx
    jge near loc_57d92
loc_57c3a:
    mov eax, dword [ebp - 0xc]
    cmp word [eax + 0xa], 0
    jge near loc_57d77
    mov eax, dword [ebp - 0x10]
    sar eax, 3
    mov al, byte [eax + 0x169568]
    mov ecx, dword [ebp - 0x10]
    mov edx, 1
    and ecx, 7
    and eax, strict dword 0xff
    shl edx, cl
    test eax, edx
    je near loc_57d77
    mov eax, dword [ebp - 0xc]
    mov eax, dword [eax + 0xe]
    sar eax, 0x10
    add eax, eax
    cmp word [eax + 0x17cee8], 0
    je near loc_57d77
    cmp word [eax + 0x1816e8], 0
    je near loc_57d77
    mov eax, dword [ebp - 0x10]
    cmp eax, dword [ebp - 0x14]
    jne short loc_57ca8
    mov eax, dword [ebp - 0x18]
    mov dword [ebp - 0x20], esi
    mov dword [ebp - 0x1c], eax
    jmp short loc_57d01
loc_57ca8:
    mov ecx, dword [ebp - 0xc]
    mov eax, dword [ebp - 0xc]
    mov edi, dword [ebp - 0x24]
    mov edx, dword [ebp - 0x28]
    mov eax, dword [eax + 4]
    mov ecx, dword [ecx]
    mov esi, eax
    mov dword [ebp - 0x6c], eax
    neg esi
    mov eax, ecx
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [ebp - 0x38]
    mov edi, dword [ebp - 0x30]
    mov esi, ecx
    add edx, eax
    mov eax, dword [ebp - 0x6c]
    mov dword [ebp - 0x1c], edx
    mov edx, dword [ebp - 0x2c]
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [ebp - 0x34]
    add edx, eax
    mov dword [ebp - 0x20], edx
loc_57d01:
    mov eax, dword [ebp - 0xc]
    mov eax, dword [eax + 6]
    sar eax, 0x10
    mov dword [ebp - 0x14], eax
    shl eax, 5
    add eax, strict dword 0x1be568
    mov edi, dword [ebp - 0x24]
    mov ecx, dword [eax]
    mov eax, dword [eax + 4]
    mov edx, dword [ebp - 0x28]
    mov esi, eax
    mov dword [ebp - 0x6c], eax
    neg esi
    mov eax, ecx
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [ebp - 0x38]
    mov edi, dword [ebp - 0x30]
    mov esi, ecx
    add edx, eax
    mov eax, dword [ebp - 0x6c]
    mov dword [ebp - 0x18], edx
    mov edx, dword [ebp - 0x2c]
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov esi, dword [ebp - 0x34]
    push byte 0x4a
    mov ebx, dword [ebp - 0x18]
    mov edx, dword [ebp - 0x20]
    add esi, eax
    mov eax, dword [ebp - 0x1c]
    mov ecx, esi
    call 0x451d7
loc_57d77:
    mov ecx, dword [ebp - 0x10]
    mov edi, dword [ebp - 0xc]
    mov edx, dword [ebp - 0x70]
    inc ecx
    add edi, 0x20
    mov dword [ebp - 0x10], ecx
    mov dword [ebp - 0xc], edi
    cmp ecx, edx
    jl near loc_57c3a
loc_57d92:
    mov ebx, dword [ebp - 0x40]
    mov ecx, dword [ebp - 0x44]
    add ebx, 0x28
    inc ecx
    mov dword [ebp - 0x40], ebx
    mov dword [ebp - 0x44], ecx
loc_57da2:
    mov eax, dword [0x217fcc]
    mov ecx, dword [ebp - 0x44]
    sar eax, 0x10
    cmp eax, ecx
    jg near loc_57bf7
    mov eax, dword [ebp - 0x54]
    shl eax, 0xf
    mov dword [ebp - 0x50], eax
    mov eax, dword [ebp - 0x58]
    xor esi, esi
    shl eax, 0xf
    mov dword [ebp - 0x3c], esi
    mov dword [ebp - 0x74], eax
loc_57dcc:
    mov eax, dword [ebp - 0x3c]
    xor ecx, ecx
    mov ax, word [eax + 0x191376]
    xor esi, esi
    cmp ax, strict word 0x1351
    jb short loc_57df2
    jbe short loc_57e01
    cmp ax, strict word 0x1603
    jb short loc_57e19
    jbe short loc_57dfa
    cmp ax, strict word 0x1a02
    je short loc_57e0f
    jmp short loc_57e19
loc_57df2:
    cmp ax, strict word 0x10a4
    je short loc_57e08
    jmp short loc_57e19
loc_57dfa:
    mov ecx, 0x1621
    jmp short loc_57e14
loc_57e01:
    mov ecx, 0x1366
    jmp short loc_57e14
loc_57e08:
    mov ecx, 0x10d7
    jmp short loc_57e14
loc_57e0f:
    mov ecx, 0x1a79
loc_57e14:
    mov esi, 1
loc_57e19:
    test esi, esi
    je near loc_57ec5
    mov eax, dword [ebp - 0x3c]
    mov edi, dword [ebp - 0x48]
    mov eax, dword [eax + 0x191368]
    sub eax, edi
    mov dword [ebp - 0x68], eax
    mov eax, dword [ebp - 0x3c]
    mov edx, dword [ebp - 0x4c]
    mov eax, dword [eax + 0x19136c]
    mov edi, dword [ebp - 0x24]
    sub eax, edx
    mov edx, dword [ebp - 0x28]
    mov dword [ebp - 0x6c], eax
    mov esi, eax
    mov eax, dword [ebp - 0x68]
    neg esi
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edi, dword [ebp - 0x30]
    mov esi, dword [ebp - 0x68]
    mov edx, dword [ebp - 0x2c]
    mov dword [ebp - 0x64], eax
    mov eax, dword [ebp - 0x6c]
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov ebx, dword [0x215c84]
    push ebx
    mov esi, dword [0x215c8c]
    push esi
    mov edi, dword [0x215c88]
    push edi
    mov edx, dword [0x215c90]
    push edx
    shl eax, 4
    push byte 0
    mov ebx, dword [ebp - 0x74]
    mov edx, dword [ebp - 0x50]
    push byte 0
    add edx, eax
    mov eax, dword [ebp - 0x64]
    push byte 0
    shl eax, 4
    push ecx
    add eax, ebx
    xor ecx, ecx
    mov ebx, 0x2000
    call ROTATE_SPRITE
loc_57ec5:
    mov ebx, dword [ebp - 0x3c]
    add ebx, 0x2c
    mov dword [ebp - 0x3c], ebx
    cmp ebx, strict dword 0x2c000
    jne near loc_57dcc
    mov eax, dword [ebp - 0x5c]
    sub eax, dword [ebp - 0x48]
    mov edi, dword [ebp - 0x4c]
    mov dword [ebp - 0x68], eax
    mov eax, dword [ebp - 0x60]
    mov edx, dword [ebp - 0x28]
    sub eax, edi
    mov edi, dword [ebp - 0x24]
    mov dword [ebp - 0x6c], eax
    mov esi, eax
    mov eax, dword [ebp - 0x68]
    neg esi
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edi, dword [ebp - 0x30]
    mov esi, dword [ebp - 0x68]
    mov edx, dword [ebp - 0x2c]
    mov dword [ebp - 0x64], eax
    mov eax, dword [ebp - 0x6c]
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [0x215c84]
    push edx
    mov edx, dword [0xbf560]
    sar edx, 0x10
    imul edx, edx, strict dword 0x623
    mov ebx, dword [0x215c8c]
    push ebx
    mov ecx, dword [0x215c88]
    push ecx
    mov esi, dword [0x215c90]
    push esi
    push byte 0
    shl eax, 4
    mov ebx, dword [ebp - 0x64]
    push byte 0
    shl ebx, 4
    push byte 0
    mov ecx, dword [edx + 0x8c0a2]
    mov edx, dword [ebp - 0x54]
    push dword 0x1b94
    shl edx, 0xf
    sar ecx, 0x10
    add edx, eax
    mov eax, dword [ebp - 0x58]
    add ecx, strict dword 0x200
    shl eax, 0xf
    and ecx, strict dword 0x7ff
    add eax, ebx
    mov ebx, 0x10000
    call ROTATE_SPRITE
loc_57f9c:
    lea esp, [ebp - 8]
    pop edi
    pop esi
    pop ebp
    ret
    times 13 db 0    ; Alignment

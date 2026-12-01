bits 32
org 0x52ba8

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4

initialize_hunt_sprites:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0xc
    mov eax, 0x4270
    call PRINT_NOTICE
    xor edx, edx
    xor ecx, ecx
    mov eax, 0x4274
    mov dword [ebp - 0x1c], edx
    mov edx, dword [0xbffeb]
    xor ebx, ebx
    call LOG_NUMBER
    call 0x59c20
    call 0x54a2c
    mov edi, 1
loc_52be5:
    xor edx, edx
    xor ah, ah
    mov word [ebx + 0x191374], dx
    mov byte [ebx + 0x191379], ah
    mov si, word [ebx + 0x191380]
    mov word [ebx + 0x191382], dx
    test cx, cx
    jl short loc_52c10
    cmp cx, 0x1000
    jl short loc_52c14
loc_52c10:
    xor edx, edx
    jmp short loc_52c4d
loc_52c14:
    movsx eax, cx
    imul eax, eax, 0x2c
    mov ax, word [eax + 0x191376]
    cmp ax, strict word 0x1351
    jb short loc_52c39
    jbe short loc_52c47
    cmp ax, strict word 0x1603
    jb short loc_52c4b
    jbe short loc_52c47
    cmp ax, strict word 0x1a02
    je short loc_52c47
    jmp short loc_52c4b
loc_52c39:
    cmp ax, strict word 0x434
    jb short loc_52c4b
    jbe short loc_52c47
    cmp ax, strict word 0x10a4
    jne short loc_52c4b
loc_52c47:
    xor edx, edx
    jmp short loc_52c4d
loc_52c4b:
    mov edx, edi
loc_52c4d:
    test edx, edx
    je near loc_52d13
    test si, si
    jl near loc_52d13
    cmp si, word [0x217fce]
    jge near loc_52d13
    movsx esi, si
    imul edx, esi, 0x28
    cmp word [edx + 0x20a07a], 0
    jne near loc_52d13
    cmp word [edx + 0x20a082], 0
    jne near loc_52d13
    mov eax, dword [ebx + 0x191370]
    sub eax, dword [edx + 0x20a070]
    test eax, eax
    jns short loc_52c9f
    neg eax
loc_52c9f:
    cmp eax, strict dword 0x400
    jle short loc_52d13
    mov eax, dword [ebx + 0x191370]
    cmp eax, dword [edx + 0x20a070]
    jge short loc_52d13
    mov eax, 0x427c
    mov edx, ecx
    call LOG_NUMBER
    mov eax, 0x42a0
    mov edx, dword [ebx + 0x191368]
    call LOG_NUMBER
    mov eax, 0x42bc
    mov edx, dword [ebx + 0x19136c]
    call LOG_NUMBER
    mov eax, 0x42d8
    mov edx, dword [ebx + 0x191370]
    call LOG_NUMBER
    mov eax, 0x42f4
    mov edx, esi
    call LOG_NUMBER
    mov eax, ecx
    xor edx, edx
    call 0x40ecd
    mov word [ebx + 0x191376], dx
    mov word [ebx + 0x191374], dx
loc_52d13:
    test ecx, ecx
    jl short loc_52d46
    cmp ecx, strict dword 0x1000
    jge short loc_52d46
    mov ax, word [ebx + 0x191376]
    cmp ax, strict word 0xa2b
    jb short loc_52d36
    jbe short loc_52d42
    cmp ax, strict word 0xbae
    je short loc_52d42
    jmp short loc_52d46
loc_52d36:
    cmp ax, strict word 0x3d0
    jb short loc_52d46
    cmp ax, strict word 0x3d1
    ja short loc_52d46
loc_52d42:
    mov eax, edi
    jmp short loc_52d48
loc_52d46:
    xor eax, eax
loc_52d48:
    test eax, eax
    je short loc_52d5b
    mov dl, 8
    mov word [ebx + 0x191374], di
    mov byte [ebx + 0x19137a], dl
loc_52d5b:
    movsx eax, cx
    call 0x51588
    test eax, eax
    je short loc_52d84
    xor dh, dh
    mov word [ebx + 0x191374], di
    mov byte [ebx + 0x19137e], dh
    mov ah, 8
    mov byte [ebx + 0x19137f], dh
    mov byte [ebx + 0x19137a], ah
loc_52d84:
    mov ax, word [ebx + 0x191376]
    cmp ax, strict word 0x3e6
    je short loc_52da3
    cmp ax, strict word 0x3e7
    je short loc_52da3
    cmp ax, strict word 0x3ef
    je short loc_52da3
    cmp ax, strict word 0x3f0
    jne short loc_52db3
loc_52da3:
    mov word [ebx + 0x191374], 0x20
    mov byte [ebx + 0x19137a], 0x7f
loc_52db3:
    cmp word [ebx + 0x191376], 0
    je short loc_52dc0
    inc dword [ebp - 0x1c]
loc_52dc0:
    inc ecx
    add ebx, 0x2c
    cmp ecx, strict dword 0x1000
    jl near loc_52be5
    mov edx, 4
    mov eax, 0x1351
    call 0x529f0
    mov edx, 4
    mov eax, 0x1603
    call 0x529f0
    mov edx, 8
    mov eax, 0x10a4
    call 0x529f0
    mov edx, 4
    mov eax, 0x1a02
    xor ecx, ecx
    call 0x529f0
    mov edx, 0x40
    mov eax, 0x1b99
    xor ebx, ebx
    call 0x529f0
    mov esi, 0x64
    mov edi, 1
loc_52e29:
    cmp word [ebx + 0x191376], 0x1351
    jne short loc_52ea3
    mov edx, 0x101
    movsx eax, cx
    mov word [ebx + 0x191374], dx
    mov edx, edi
    call 0x51390
    mov edx, 0x7d
    mov eax, 5
    call 0x52ab8
    add al, 0xa
    mov edx, 0x7d
    mov byte [ebx + 0x19137c], al
    mov eax, 5
    call 0x52ab8
    add al, 0xa
    mov byte [ebx + 0x19137d], al
    mov eax, dword [ebx + 0x191374]
    sar eax, 0x10
    mov dx, word [nosplit eax*2 + 0x17cee8]
    movsx edx, dx
    mov al, byte [ebx + 0x19137c]
    and eax, strict dword 0xff
    imul edx
    shrd eax, edx, 7
    mov byte [ebx + 0x19137a], al
loc_52ea3:
    cmp word [ebx + 0x191376], 0x1603
    jne short loc_52f1a
    mov edx, 0x101
    movsx eax, cx
    mov word [ebx + 0x191374], dx
    mov edx, edi
    call 0x51390
    mov eax, 7
    mov edx, esi
    call 0x52ab8
    add al, 0xe
    mov edx, esi
    mov byte [ebx + 0x19137c], al
    mov eax, 7
    call 0x52ab8
    add al, 0xe
    mov byte [ebx + 0x19137d], al
    mov eax, dword [ebx + 0x191374]
    sar eax, 0x10
    mov dl, byte [ebx + 0x19137c]
    mov ax, word [nosplit eax*2 + 0x17cee8]
    mov byte [ebp - 0x18], dl
    movsx edx, ax
    xor eax, eax
    mov al, byte [ebp - 0x18]
    imul edx
    shrd eax, edx, 7
    mov byte [ebx + 0x19137a], al
loc_52f1a:
    cmp word [ebx + 0x191376], 0x10a4
    jne short loc_52f8e
    mov edx, 0x101
    movsx eax, cx
    mov word [ebx + 0x191374], dx
    mov edx, edi
    call 0x51390
    mov eax, 4
    mov edx, esi
    call 0x52ab8
    add al, 8
    mov edx, esi
    mov byte [ebx + 0x19137c], al
    mov eax, 4
    call 0x52ab8
    add al, 8
    mov byte [ebx + 0x19137d], al
    mov eax, dword [ebx + 0x191374]
    sar eax, 0x10
    mov dx, word [nosplit eax*2 + 0x17cee8]
    movsx edx, dx
    mov al, byte [ebx + 0x19137c]
    and eax, strict dword 0xff
    imul edx
    shrd eax, edx, 7
    mov byte [ebx + 0x19137a], al
loc_52f8e:
    cmp word [ebx + 0x191376], 0x1a02
    jne short loc_53005
    mov edx, 0x101
    movsx eax, cx
    mov word [ebx + 0x191374], dx
    mov edx, edi
    call 0x51390
    mov eax, 4
    mov edx, esi
    call 0x52ab8
    add al, 8
    mov edx, esi
    mov byte [ebx + 0x19137c], al
    mov eax, 4
    call 0x52ab8
    add al, 8
    mov byte [ebx + 0x19137d], al
    mov eax, dword [ebx + 0x191374]
    sar eax, 0x10
    mov dl, byte [ebx + 0x19137c]
    mov ax, word [nosplit eax*2 + 0x17cee8]
    mov byte [ebp - 0x18], dl
    movsx edx, ax
    xor eax, eax
    mov al, byte [ebp - 0x18]
    imul edx
    shrd eax, edx, 7
    mov byte [ebx + 0x19137a], al
loc_53005:
    cmp word [ebx + 0x191376], 0x1b99
    jne short loc_5303c
    xor edx, edx
    mov word [ebx + 0x191374], dx
    call 0x50fe0
    shl eax, 3
    mov edx, dword [ebx + 0x191370]
    sub edx, eax
    movsx eax, cx
    mov dword [ebx + 0x191370], edx
    mov edx, 0x321
    call 0x51390
loc_5303c:
    inc ecx
    add ebx, 0x2c
    cmp ecx, strict dword 0x1000
    jl near loc_52e29
    mov edx, dword [0x217fcc]
    mov eax, 0x4310
    sar edx, 0x10
    call LOG_NUMBER
    mov edx, dword [0x217fca]
    mov eax, 0x4320
    sar edx, 0x10
    xor ecx, ecx
    call LOG_NUMBER
    mov edx, dword [ebp - 0x1c]
    mov eax, 0x432c
    xor ebx, ebx
    call LOG_NUMBER
    jmp short loc_5309e
loc_53085:
    mov eax, dword [ebx + 0x1be572]
    sar eax, 0x10
    cmp eax, -1
    je short loc_5309a
    and byte [ebx + 0x1be576], 0xbf
loc_5309a:
    add ebx, 0x20
    inc ecx
loc_5309e:
    mov eax, dword [0x217fca]
    sar eax, 0x10
    cmp ecx, eax
    jl short loc_53085
    xor edx, edx
    xor ecx, ecx
    xor eax, eax
    xor ebx, ebx
loc_530b2:
    cmp dword [eax + 0x169e68], 0
    je short loc_530d9
    mov esi, dword [ebx + 0x17cee6]
    sar esi, 0x10
    mov dword [ebp - 0x20], esi
    mov esi, dword [ebx + 0x1816e6]
    mov edi, dword [ebp - 0x20]
    sar esi, 0x10
    imul esi, edi
    inc ecx
    add edx, esi
loc_530d9:
    add ebx, 2
    add eax, 4
    cmp ebx, strict dword 0x4800
    jne short loc_530b2
    mov eax, 0x433c
    call LOG_NUMBER
    mov eax, 0x4348
    mov edx, ecx
    call LOG_NUMBER
    call 0x55f8c
    call 0x566f0
    call 0x558f4
    call 0x56ab8
    call 0x573c0
    call 0x59314
    mov eax, dword [0xbffeb]
    call 0x527bc
    call 0x55184
    call 0x57b24
    call 0x58388
    call 0x59b50
    mov eax, dword [0xbffeb]
    call 0x59f80
    call 0x299c0
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

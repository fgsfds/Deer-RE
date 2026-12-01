bits 32
org 0x2b78c

%define PRINT_NOTICE 0x5130c
%define GAME_EXIT 0x14f28
%define SPAWN 0x15ee0
%define KRAND 0x46fa0
%define ROTATE_SPRITE 0x47f83

play_music:
    push ebp
    mov ebp, esp
    movsx edx, ax
    mov eax, 0x330c
    call 0x51350
    xor eax, eax
    mov esp, ebp
    pop ebp
    ret 4

xyz_sound:
    push ebp
    mov ebp, esp
    push esi
    push edi
    sub esp, 0x34
    mov edi, eax
    mov word [ebp - 0x14], dx
    mov dword [ebp - 0x34], ebx
    mov dword [ebp - 0x24], ecx
    test dx, dx
    jl short loc_2b7c4
    cmp dx, 0x1000
    jl short loc_2b7d8
loc_2b7c4:
    mov eax, 0x3320
    call PRINT_NOTICE
    mov eax, 0xffffffff
    jmp near loc_2be19
loc_2b7d8:
    cmp ax, strict word 0x1f4
    jge near loc_2b86f
    cmp dword [0xc00b8], 0xd
    je near loc_2b86f
    cwde
    test byte [eax + 0xbcd5c], 8
    je short loc_2b806
    cmp dword [0xbfb53], 0
    jne near loc_2b86f
loc_2b806:
    cmp dword [0xc0058], 0
    je short loc_2b86f
    movsx ebx, di
    mov edx, ebx
    lea eax, [ebx*4]
    sub eax, ebx
    cmp dword [edx + eax*4 + 0xbd9d1], 3
    jg short loc_2b86f
    xor eax, eax
    mov al, byte [ebx + 0xbcf50]
    call 0x5f1dc
    test eax, eax
    je short loc_2b86f
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov cx, word [eax + 0x8c120]
    test cx, cx
    jle short loc_2b858
    cmp cx, 0x4e
    jle short loc_2b86f
loc_2b858:
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    test byte [eax + 0x8c34c], 1
    je short loc_2b87d
loc_2b86f:
    mov eax, 0xffffffff
    lea esp, [ebp - 8]
    pop edi
    pop esi
    pop ebp
    ret 4
loc_2b87d:
    movsx eax, di
    test byte [eax + 0xbcd5c], 4
    je near loc_2b92f
    cmp dword [0xc005c], 0
    je short loc_2b8da
    cmp dword [0xbffe3], 1
    jle short loc_2b8e8
    mov edx, dword [ebp - 0x16]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    shl eax, 2
    cmp word [eax + 0x191376], 0xf05
    jne short loc_2b8e8
    mov bx, word [0xbf562]
    cmp bx, word [eax + 0x19138a]
    je short loc_2b8e8
    cmp dword [0xbfb4b], 1
    je short loc_2b8e8
loc_2b8da:
    mov eax, 0xffffffff
    lea esp, [ebp - 8]
    pop edi
    pop esi
    pop ebp
    ret 4
loc_2b8e8:
    xor ebx, ebx
    xor esi, esi
loc_2b8ec:
    mov edx, esi
    mov ecx, dword [esi + 0xbd9d1]
    xor eax, eax
    test ecx, ecx
    jle short loc_2b923
loc_2b8fa:
    cmp dword [edx + 0xbd9d1], 0
    jle short loc_2b91a
    test byte [ebx + 0xbcd5c], 4
    je short loc_2b91a
    mov eax, 0xffffffff
    lea esp, [ebp - 8]
    pop edi
    pop esi
    pop ebp
    ret 4
loc_2b91a:
    inc eax
    cmp eax, dword [edx + 0xbd9d1]
    jl short loc_2b8fa
loc_2b923:
    inc ebx
    add esi, 0xd
    cmp ebx, strict dword 0x1f4
    jl short loc_2b8ec
loc_2b92f:
    mov eax, dword [0xbf560]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, dword [eax + 0x8c04c]
    mov esi, dword [ebp + 8]
    mov dword [ebp - 0x1c], edx
    mov edx, dword [eax + 0x8c050]
    mov ecx, dword [eax + 0x8c048]
    mov dword [ebp - 0x2c], edx
    mov dx, word [eax + 0x8c0aa]
    mov ebx, dword [ebp - 0x2c]
    mov word [ebp - 0x10], dx
    mov edx, dword [eax + 0x8c0a2]
    mov eax, dword [eax + 0x8c0aa]
    sar edx, 0x10
    sar eax, 0x10
    sub ebx, esi
    add edx, eax
    mov eax, dword [ebp - 0x24]
    mov dword [ebp - 0x3c], edx
    mov edx, dword [ebp - 0x1c]
    mov esi, dword [ebp - 0x34]
    sub edx, eax
    mov eax, ecx
    sar ebx, 4
    sub eax, esi
    mov ecx, dword [ebp - 0x14]
    call 0x608fc
    mov edx, eax
    mov esi, eax
    test cx, cx
    jl near loc_2ba1e
    movsx eax, di
    test byte [eax + 0xbcd5c], 0x10
    jne short loc_2ba1e
    mov ebx, dword [ebp - 0x16]
    sar ebx, 0x10
    lea eax, [ebx*4]
    sub eax, ebx
    shl eax, 2
    sub eax, ebx
    lea ebx, [eax*4]
    cmp word [ebx + 0x191376], 5
    jne short loc_2ba1e
    cmp word [ebx + 0x19138e], 0x3e7
    jge short loc_2ba1e
    mov eax, dword [ebx + 0x19137e]
    sar eax, 0x10
    mov dword [ebp - 0x38], eax
    mov ecx, dword [ebp - 0x38]
    shl eax, 2
    add eax, ecx
    mov ax, word [nosplit eax*8 + 0x20a08a]
    xor ah, ah
    cmp ax, strict word 9
    jge short loc_2ba1e
    mov ebx, dword [ebx + 0x19138e]
    sar ebx, 0x10
    mov eax, edx
    inc ebx
    mov edx, eax
    sar edx, 0x12
    shl eax, 0xe
    idiv ebx
    mov esi, eax
loc_2ba1e:
    movsx edx, di
    mov ax, word [nosplit edx*2 + 0x1ef68]
    mov word [ebp - 0xc], ax
    mov dx, word [nosplit edx*2 + 0x1eb80]
    mov ecx, dword [ebp - 0xe]
    movsx eax, dx
    sar ecx, 0x10
    mov dword [ebp - 0x28], eax
    sub eax, ecx
    test eax, eax
    jns short loc_2ba49
    neg eax
loc_2ba49:
    mov ebx, eax
    mov dword [ebp - 0x20], eax
    test eax, eax
    je short loc_2ba7e
    cmp dx, word [ebp - 0xc]
    jle short loc_2ba68
    call 0x611ef
    mov edx, eax
    sar edx, 0x1f
    idiv ebx
    add ecx, edx
    jmp short loc_2ba7e
loc_2ba68:
    call 0x611ef
    mov edx, eax
    sar edx, 0x1f
    idiv ebx
    mov eax, dword [ebp - 0x28]
    add eax, edx
    mov dword [ebp - 0x18], eax
    jmp short loc_2ba81
loc_2ba7e:
    mov dword [ebp - 0x18], ecx
loc_2ba81:
    movsx eax, di
    mov eax, dword [nosplit eax*2 + 0x1fb1e]
    sar eax, 0x10
    add esi, eax
    je short loc_2bafd
    mov edx, dword [ebp - 0x16]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    shl eax, 2
    cmp word [eax + 0x191376], 5
    je short loc_2bafd
    mov edx, dword [eax + 0x19137e]
    sar edx, 0x10
    push edx
    mov edx, dword [eax + 0x191370]
    sub edx, strict dword 0x1800
    mov ecx, dword [ebp - 0x12]
    push edx
    mov edx, dword [eax + 0x19136c]
    mov ebx, dword [eax + 0x191368]
    push edx
    sar ecx, 0x10
    mov eax, dword [ebp - 0x20]
    push ebx
    mov ebx, dword [ebp - 0x2c]
    mov edx, dword [ebp - 0x1c]
    sub ebx, strict dword 0x1800
    call 0x41280
    test eax, eax
    jne short loc_2bafd
    mov eax, esi
    sar eax, 2
    add esi, eax
loc_2bafd:
    mov eax, dword [0xbf560]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, dword [eax + 0x8c0a8]
    sar edx, 0x10
    lea eax, [edx*4]
    add eax, edx
    cmp word [nosplit eax*8 + 0x20a08a], 2
    jne short loc_2bb3b
    movsx eax, di
    test byte [eax + 0xbcd5c], 4
    jne short loc_2bb3b
    mov dword [ebp - 0x18], 0xfffffd00
loc_2bb3b:
    cmp esi, strict dword 0x7ad4
    jle short loc_2bb70
    mov edx, dword [ebp - 0x16]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    cmp word [nosplit eax*4 + 0x191376], 5
    je short loc_2bb70
    mov eax, 0xffffffff
    lea esp, [ebp - 8]
    pop edi
    pop esi
    pop ebp
    ret 4
loc_2bb70:
    movsx edx, di
    lea ecx, [edx*4]
    sub ecx, edx
    shl ecx, 2
    add ecx, edx
    cmp dword [ecx + 0xbd9d1], 0
    jle short loc_2bbf1
    mov ebx, dword [ebp - 0x16]
    sar ebx, 0x10
    lea eax, [ebx*4]
    sub eax, ebx
    shl eax, 2
    sub eax, ebx
    lea ebx, [eax*4]
    cmp word [ebx + 0x191376], 5
    je short loc_2bbf1
    lea eax, [edx*4]
    sub eax, edx
    mov ax, word [nosplit eax*8 + 0x7f3a0]
    cmp ax, word [ebp - 0x14]
    je short loc_2bbea
    cmp dword [ecx + 0xbd9d1], 1
    jg short loc_2bbea
    mov eax, 0x191368
    add eax, ebx
    call 0x14814
    test ax, ax
    je short loc_2bbf1
    cmp word [ebx + 0x191392], 0
    jg short loc_2bbf1
loc_2bbea:
    mov eax, edx
    call stop_env_sound
loc_2bbf1:
    mov edx, dword [ebp - 0x16]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    shl eax, 2
    cmp word [eax + 0x191376], 0xf05
    jne short loc_2bc29
    mov bx, word [0xbf562]
    cmp bx, word [eax + 0x19138a]
    jne short loc_2bc29
    xor ebx, ebx
    xor esi, esi
    jmp short loc_2bc4f
loc_2bc29:
    mov edx, dword [ebp - 0x1c]
    mov ebx, dword [ebp - 0x24]
    mov eax, dword [ebp - 0x20]
    mov ecx, dword [ebp - 0x34]
    sub edx, ebx
    mov ebx, dword [ebp - 0x3c]
    sub eax, ecx
    add ebx, strict dword 0x800
    call 0x3b4fc
    sub ebx, eax
    and ebx, strict dword 0x7ff
loc_2bc4f:
    movsx edx, di
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    add eax, edx
    cmp dword [eax + 0xbd9c8], 0
    jne short loc_2bc82
    xor eax, eax
    mov ax, di
    call 0x2b6c0
    test al, al
    jne short loc_2bca0
    xor eax, eax
    lea esp, [ebp - 8]
    pop edi
    pop esi
    pop ebp
    ret 4
loc_2bc82:
    cmp byte [eax + 0xbd9cc], 0xc8
    jae short loc_2bc94
    mov byte [eax + 0xbd9cc], 0xc8
    jmp short loc_2bca0
loc_2bc94:
    mov dl, byte [eax + 0xbd9cc]
    inc byte [eax + 0xbd9cc]
loc_2bca0:
    movsx eax, di
    test byte [eax + 0xbcd5c], 0x10
    je short loc_2bcae
    xor esi, esi
loc_2bcae:
    cmp esi, strict dword 0x1a40
    jge short loc_2bcbb
    mov esi, 0x1a40
loc_2bcbb:
    movsx edx, di
    lea eax, [edx*4]
    sub eax, edx
    mov ecx, esi
    shl eax, 2
    sar ecx, 6
    add eax, edx
    test byte [edx + 0xbcd5c], 1
    je near loc_2bd6c
    cmp dword [eax + 0xbd9d1], 0
    jle short loc_2bcf5
    mov eax, 0xffffffff
    lea esp, [ebp - 8]
    pop edi
    pop esi
    pop ebp
    ret 4
loc_2bcf5:
    lea esi, [edx*4]
    mov eax, dword [eax + 0xbd9c8]
    mov dword [ebp - 0x30], esi
    mov bx, word [eax + 0x14]
    cmp byte [eax], 0x43
    jne short loc_2bd3d
    movsx esi, di
    mov dl, byte [edx + 0xbcf50]
    push esi
    and edx, strict dword 0xff
    push edx
    push byte 0
    xor edx, edx
    push ecx
    mov dx, bx
    mov ebx, dword [ebp - 0x30]
    push ecx
    mov ebx, dword [ebx + 0x1f350]
    mov ecx, dword [ebp - 0x18]
    add ebx, edx
    call 0x5f278
    jmp short loc_2bdae
loc_2bd3d:
    movsx esi, di
    mov dl, byte [edx + 0xbcf50]
    push esi
    and edx, strict dword 0xff
    push edx
    push byte 0
    xor edx, edx
    push ecx
    mov dx, bx
    mov ebx, dword [ebp - 0x30]
    push ecx
    mov ebx, dword [ebx + 0x1f350]
    mov ecx, dword [ebp - 0x18]
    add ebx, edx
    call 0x5f2ec
    jmp short loc_2bdae
loc_2bd6c:
    mov eax, dword [eax + 0xbd9c8]
    sar ebx, 6
    cmp byte [eax], 0x43
    jne short loc_2bd95
    movsx esi, di
    mov dl, byte [edx + 0xbcf50]
    push esi
    and edx, strict dword 0xff
    push edx
    mov edx, dword [ebp - 0x18]
    call 0x5f32c
    jmp short loc_2bdae
loc_2bd95:
    movsx esi, di
    mov dl, byte [edx + 0xbcf50]
    push esi
    and edx, strict dword 0xff
    push edx
    mov edx, dword [ebp - 0x18]
    call 0x5f35c
loc_2bdae:
    mov ecx, eax
    test ecx, ecx
    jle short loc_2bdfa
    movsx esi, di
    lea eax, [esi*4]
    sub eax, esi
    shl eax, 2
    lea edx, [esi + eax]
    mov ebx, dword [edx + 0xbd9d1]
    lea edi, [ebx*4]
    lea eax, [esi*4]
    sub edi, ebx
    sub eax, esi
    add edi, edi
    mov ebx, dword [ebp - 0x14]
    mov word [edi + eax*8 + 0x7f3a0], bx
    mov dword [edi + eax*8 + 0x7f3a2], ecx
    inc dword [edx + 0xbd9d1]
    jmp short loc_2be17
loc_2bdfa:
    movsx edx, di
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    add eax, edx
    mov dl, byte [eax + 0xbd9cc]
    dec byte [eax + 0xbd9cc]
loc_2be17:
    mov eax, ecx
loc_2be19:
    lea esp, [ebp - 8]
    pop edi
    pop esi
    pop ebp
    ret 4
    db 0x8b, 0xc0            ; mov eax, eax alignment

sound:
    push ebp
    mov ebp, esp
    push edx
    movsx edx, ax
    mov eax, 0x3348
    call 0x51350
    lea esp, [ebp - 4]
    pop edx
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 8
    mov esi, eax
    cmp ax, strict word 0x1f4
    jge near loc_2c08a
    mov edx, dword [0xc0058]
    test edx, edx
    je near loc_2c08a
    cmp dword [0xc00b8], 0xd
    je near loc_2c08a
    test edx, edx
    je near loc_2c08a
    cmp dword [0xc005c], 0
    jne short loc_2be8d
    cwde
    test byte [eax + 0xbcd5c], 4
    jne near loc_2c08a
loc_2be8d:
    movsx eax, si
    test byte [eax + 0xbcd5c], 8
    je short loc_2bea6
    cmp dword [0xbfb53], 0
    jne near loc_2c08a
loc_2bea6:
    movsx edx, si
    xor eax, eax
    mov al, byte [edx + 0xbcf50]
    call 0x5f1dc
    test eax, eax
    je near loc_2c08a
    lea edi, [nosplit edx*2]
    mov dx, word [edi + 0x1ef68]
    movsx eax, dx
    mov di, word [edi + 0x1eb80]
    mov dword [ebp - 0x18], eax
    movsx ebx, di
    mov ecx, dword [ebp - 0x18]
    mov eax, ebx
    sub eax, ecx
    test eax, eax
    jns short loc_2bee9
    neg eax
loc_2bee9:
    mov ecx, eax
    test ax, ax
    je short loc_2bf1a
    cmp dx, di
    jge short loc_2bf09
    call 0x611ef
    mov edx, eax
    movsx ebx, cx
    sar edx, 0x1f
    idiv ebx
    add edx, dword [ebp - 0x18]
    jmp short loc_2bf1a
loc_2bf09:
    call 0x611ef
    mov edx, eax
    movsx ecx, cx
    sar edx, 0x1f
    idiv ecx
    add edx, ebx
loc_2bf1a:
    mov ecx, edx
    movsx edx, si
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    add eax, edx
    cmp dword [eax + 0xbd9c8], 0
    jne short loc_2bf4a
    xor eax, eax
    mov ax, si
    call 0x2b6c0
    test al, al
    je near loc_2c08a
    jmp short loc_2bf68
loc_2bf4a:
    cmp byte [eax + 0xbd9cc], 0xc8
    jae short loc_2bf5c
    mov byte [eax + 0xbd9cc], 0xc8
    jmp short loc_2bf68
loc_2bf5c:
    mov dl, byte [eax + 0xbd9cc]
    inc byte [eax + 0xbd9cc]
loc_2bf68:
    movsx edx, si
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    mov bl, byte [edx + 0xbcd5c]
    add eax, edx
    test bl, 1
    je near loc_2c01c
    lea ebx, [edx*4]
    mov eax, dword [eax + 0xbd9c8]
    mov dword [ebp - 0x1c], ebx
    cmp byte [eax], 0x43
    jne short loc_2bfdd
    movsx ebx, si
    mov dl, byte [edx + 0xbcf50]
    xor edi, edi
    push ebx
    mov di, word [eax + 0x14]
    and edx, strict dword 0xff
    push edx
    push dword 0x96
    mov ebx, dword [ebp - 0x1c]
    push dword 0x96
    movsx ecx, cx
    mov ebx, dword [ebx + 0x1f350]
    push dword 0x96
    mov edx, edi
    add ebx, edi
    call 0x5f278
    jmp near loc_2c069
loc_2bfdd:
    movsx ebx, si
    mov dl, byte [edx + 0xbcf50]
    xor edi, edi
    push ebx
    mov di, word [eax + 0x14]
    and edx, strict dword 0xff
    push edx
    push dword 0x96
    mov edx, dword [ebp - 0x1c]
    push dword 0x96
    mov edx, dword [edx + 0x1f350]
    movsx ecx, cx
    add edx, edi
    push dword 0x96
    mov ebx, edx
    mov edx, edi
    call 0x5f2ec
    jmp short loc_2c069
loc_2c01c:
    mov eax, dword [eax + 0xbd9c8]
    cmp byte [eax], 0x43
    jne short loc_2c049
    movsx ebx, si
    mov dl, byte [edx + 0xbcf50]
    push ebx
    and edx, strict dword 0xff
    xor ebx, ebx
    push edx
    movsx edx, cx
    mov ecx, 0x69
    call 0x5f32c
    jmp short loc_2c069
loc_2c049:
    movsx ebx, si
    mov dl, byte [edx + 0xbcf50]
    push ebx
    and edx, strict dword 0xff
    xor ebx, ebx
    push edx
    movsx edx, cx
    mov ecx, 0x69
    call 0x5f35c
loc_2c069:
    test eax, eax
    jg short loc_2c08a
    movsx edx, si
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    add eax, edx
    mov dl, byte [eax + 0xbd9cc]
    dec byte [eax + 0xbd9cc]
loc_2c08a:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    push ebp
    mov ebp, esp
    xor edx, edx
    mov dx, ax
    mov eax, 0x3358
    call 0x51350
    xor eax, eax
    mov esp, ebp
    pop ebp
    ret

stop_sound:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push esi
    mov ebx, eax
    cmp ax, strict word 0x1f4
    jb short loc_2c0c1
    mov eax, 0xffffffff
    jmp short loc_2c0f4
loc_2c0c1:
    movsx esi, dx
    lea eax, [esi*4]
    sub eax, esi
    shl eax, 2
    sub eax, esi
    mov edx, dword [nosplit eax*4 + 0x191370]
    mov ecx, dword [nosplit eax*4 + 0x19136c]
    push edx
    mov edx, dword [nosplit eax*4 + 0x191368]
    movsx eax, bx
    mov ebx, edx
    mov edx, esi
    call xyz_sound
loc_2c0f4:
    lea esp, [ebp - 0xc]
    pop esi
    pop ecx
    pop ebx
    pop ebp
    ret

stop_env_sound:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    test ax, ax
    jl short loc_2c10d
    cmp ax, strict word 0x1f4
    jl short loc_2c119
loc_2c10d:
    mov eax, 0x3370
    call PRINT_NOTICE
    jmp short loc_2c15c
loc_2c119:
    movsx edx, ax
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    add eax, edx
    mov ebx, dword [eax + 0xbd9d1]
    test ebx, ebx
    jle short loc_2c15c
    dec ebx
    lea ecx, [ebx*4]
    lea eax, [edx*4]
    sub ecx, ebx
    sub eax, edx
    add ecx, ecx
    mov eax, dword [ecx + eax*8 + 0x7f3a2]
    call 0x5f448
    mov eax, edx
    call 0x2c4ec
loc_2c15c:
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push esi
    push edi
    mov ecx, eax
    mov edi, edx
    test ax, ax
    jl short loc_2c17a
    cmp ax, strict word 0x1f4
    jl short loc_2c186
loc_2c17a:
    mov eax, 0x3384
    call PRINT_NOTICE
    jmp short loc_2c1df
loc_2c186:
    movsx ebx, ax
    lea edx, [ebx*4]
    sub edx, ebx
    shl edx, 2
    add edx, ebx
    cmp dword [edx + 0xbd9d1], 0
    jle short loc_2c1df
    mov si, word [edx + 0xbd9d1]
    xor eax, eax
    test si, si
    jle short loc_2c1df
loc_2c1ae:
    movsx edx, cx
    imul edx, edx, 0x18
    movsx ebx, ax
    imul ebx, ebx, 6
    add edx, ebx
    cmp di, word [edx + 0x7f3a0]
    jne short loc_2c1d9
    mov eax, dword [edx + 0x7f3a2]
    call 0x5f448
    lea esp, [ebp - 0x10]
    pop edi
    pop esi
    pop ecx
    pop ebx
    pop ebp
    ret
loc_2c1d9:
    inc eax
    cmp ax, si
    jl short loc_2c1ae
loc_2c1df:
    lea esp, [ebp - 0x10]
    pop edi
    pop esi
    pop ecx
    pop ebx
    pop ebp
    ret

pan_3d_sound:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x30
    xor edx, edx
    mov dword [0xc5874], edx
    mov edx, dword [0xbfaf9]
    sar edx, 0x10
    cmp edx, -1
    jne short loc_2c24f
    mov eax, dword [0xbf560]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, dword [eax + 0x8c048]
    mov dword [ebp - 0x40], edx
    mov edx, dword [eax + 0x8c04c]
    mov dword [ebp - 0x30], edx
    mov edx, dword [eax + 0x8c050]
    mov dword [ebp - 0x44], edx
    mov dx, word [eax + 0x8c0aa]
    mov bx, word [eax + 0x8c0ac]
    mov word [ebp - 0x1c], dx
    mov dx, word [eax + 0x8c0a4]
    add edx, ebx
    jmp short loc_2c28f
loc_2c24f:
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    mov edx, dword [nosplit eax*4 + 0x191368]
    mov dword [ebp - 0x40], edx
    mov edx, dword [nosplit eax*4 + 0x19136c]
    mov dword [ebp - 0x30], edx
    mov edx, dword [nosplit eax*4 + 0x191370]
    mov dword [ebp - 0x44], edx
    mov dx, word [nosplit eax*4 + 0x191380]
    mov word [ebp - 0x1c], dx
    mov dx, word [nosplit eax*4 + 0x191384]
loc_2c28f:
    mov eax, dword [ebp - 0x44]
    add dh, 8
    xor edi, edi
    sub eax, strict dword 0x1800
    mov dword [ebp - 0x20], edx
    mov dword [ebp - 0x38], eax
loc_2c2a2:
    xor ecx, ecx
    mov word [ebp - 0x28], cx
    jmp near loc_2c4bd
loc_2c2ad:
    imul eax, eax, 0x18
    imul edx, edx, 6
    mov ax, word [edx + eax + 0x7f3a0]
    mov word [ebp - 0x24], ax
    mov esi, dword [ebp - 0x26]
    sar esi, 0x10
    imul esi, esi, 0x2c
    mov eax, dword [esi + 0x191368]
    mov dword [ebp - 0x2c], eax
    mov eax, dword [esi + 0x19136c]
    mov dword [ebp - 0x34], eax
    mov eax, dword [esi + 0x191370]
    mov dword [ebp - 0x3c], eax
    cmp word [esi + 0x191376], 0xf05
    jne short loc_2c30b
    mov dx, word [0xbf562]
    cmp dx, word [esi + 0x19138a]
    jne short loc_2c30b
    xor ecx, ecx
    xor esi, esi
    mov word [ebp - 0x18], cx
    jmp near loc_2c3b1
loc_2c30b:
    mov esi, dword [ebp - 0x30]
    mov eax, dword [ebp - 0x34]
    mov ecx, dword [ebp - 0x40]
    mov edx, dword [ebp - 0x2c]
    sub esi, eax
    sub ecx, edx
    mov edx, esi
    mov eax, ecx
    call 0x3b4fc
    mov edx, dword [ebp - 0x20]
    sub edx, eax
    mov word [ebp - 0x18], dx
    mov ah, byte [ebp - 0x17]
    and ah, 7
    mov ebx, dword [ebp - 0x44]
    mov byte [ebp - 0x17], ah
    sub ebx, dword [ebp - 0x3c]
    mov edx, esi
    sar ebx, 4
    mov eax, ecx
    call 0x608fc
    mov ebx, dword [ebp - 0x24]
    mov edx, eax
    mov esi, eax
    test bx, bx
    jl short loc_2c3b1
    movsx eax, di
    test byte [eax + 0xbcd5c], 0x10
    jne short loc_2c3b1
    mov eax, dword [ebp - 0x26]
    sar eax, 0x10
    imul eax, eax, 0x2c
    cmp word [eax + 0x191376], 5
    jne short loc_2c3b1
    cmp word [eax + 0x19138e], 0x3e7
    jge short loc_2c3b1
    mov ebx, dword [eax + 0x19137e]
    sar ebx, 0x10
    imul ebx, ebx, 0x28
    mov bx, word [ebx + 0x20a08a]
    xor bh, bh
    cmp bx, 9
    jge short loc_2c3b1
    mov ebx, dword [eax + 0x19138e]
    sar ebx, 0x10
    mov eax, edx
    inc ebx
    mov edx, eax
    sar edx, 0x12
    shl eax, 0xe
    idiv ebx
    mov esi, eax
loc_2c3b1:
    movsx eax, di
    mov eax, dword [nosplit eax*2 + 0x1fb1e]
    sar eax, 0x10
    add esi, eax
    je short loc_2c40f
    mov eax, dword [ebp - 0x26]
    sar eax, 0x10
    imul eax, eax, 0x2c
    cmp word [eax + 0x191376], 5
    je short loc_2c40f
    mov eax, dword [eax + 0x19137e]
    sar eax, 0x10
    push eax
    mov eax, dword [ebp - 0x3c]
    sub eax, strict dword 0x1800
    mov edx, dword [ebp - 0x34]
    push eax
    mov ebx, dword [ebp - 0x2c]
    mov ecx, dword [ebp - 0x1e]
    push edx
    sar ecx, 0x10
    mov eax, dword [ebp - 0x40]
    push ebx
    mov edx, dword [ebp - 0x30]
    mov ebx, dword [ebp - 0x38]
    call 0x41280
    test eax, eax
    jne short loc_2c40f
    mov eax, esi
    sar eax, 2
    add esi, eax
loc_2c40f:
    mov eax, dword [ebp - 0x26]
    sar eax, 0x10
    imul eax, eax, 0x2c
    cmp word [eax + 0x191376], 5
    jne short loc_2c433
    cmp word [eax + 0x19138e], 0x3e7
    jge short loc_2c433
    inc dword [0xc5874]
loc_2c433:
    cmp esi, strict dword 0x7ad4
    jle short loc_2c458
    mov eax, dword [ebp - 0x26]
    sar eax, 0x10
    imul eax, eax, 0x2c
    cmp word [eax + 0x191376], 5
    je short loc_2c458
    movsx eax, di
    call stop_env_sound
    jmp short loc_2c4b9
loc_2c458:
    movsx eax, di
    imul eax, eax, 0xd
    cmp dword [eax + 0xbd9c8], 0
    jne short loc_2c475
    xor eax, eax
    mov ax, di
    call 0x2b6c0
    test al, al
    je short loc_2c4b9
loc_2c475:
    movsx eax, di
    test byte [eax + 0xbcd5c], 0x10
    je short loc_2c483
    xor esi, esi
loc_2c483:
    cmp esi, strict dword 0x1a40
    jge short loc_2c490
    mov esi, 0x1a40
loc_2c490:
    movsx eax, di
    imul ecx, eax, 0x18
    mov eax, dword [ebp - 0x2a]
    sar eax, 0x10
    imul eax, eax, 6
    mov edx, dword [ebp - 0x1a]
    mov ebx, esi
    sar edx, 0x10
    sar ebx, 6
    sar edx, 6
    mov eax, dword [ecx + eax + 0x7f3a2]
    call 0x5f418
loc_2c4b9:
    inc word [ebp - 0x28]
loc_2c4bd:
    movsx eax, di
    imul ebx, eax, 0xd
    mov edx, dword [ebp - 0x2a]
    sar edx, 0x10
    cmp edx, dword [ebx + 0xbd9d1]
    jl near loc_2c2ad
    inc edi
    cmp di, 0x1f4
    jl near loc_2c2a2
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    nop

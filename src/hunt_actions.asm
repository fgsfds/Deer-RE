bits 32
org 0x562da

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define ROTATE_SPRITE 0x47f83
%define HITSCAN 0x414ef
%define INSERT_SPRITE 0x40d50
%define CHANGE_SPRITE_SECT 0x410f9

    times 6 db 0    ; Alignment
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    mov ecx, dword [0xa848]
    mov ebx, eax
    test eax, eax
    jl short loc_562f9
    cmp eax, 0xf
    jl short loc_56300
loc_562f9:
    xor eax, eax
    jmp near loc_563b5
loc_56300:
    cmp eax, ecx
    je near loc_563b5
    lea eax, [ecx*4]
    lea edx, [ecx + eax]
    shl edx, 2
    mov eax, dword [0x216f7c]
    mov esi, dword [0xa850]
    mov edi, dword [edx + 0xa858]
    sub eax, esi
    cmp eax, edi
    jbe near loc_563b3
    mov eax, ecx
    cmp ecx, 0xa
    jb short loc_56340
    jbe short loc_56347
    cmp ecx, 0xe
    je short loc_5637c
    jmp short loc_563a7
loc_56340:
    cmp ecx, 2
    je short loc_56388
    jmp short loc_563a7
loc_56347:
    mov eax, dword [0xcf65c]
    mov edx, 0x48b4
    sar eax, 0x10
    call 0x51408
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, dword [eax + 0x8c106]
    mov eax, 1
    sar edx, 0x10
    call 0x51c68
    jmp short loc_563a7
loc_5637c:
    mov dword [0xa84c], 6
    jmp short loc_563a7
loc_56388:
    mov edx, dword [0xa84c]
    test edx, edx
    jne short loc_5639e
    mov eax, 0x48c8
    call PRINT_NOTICE
    jmp short loc_563a7
loc_5639e:
    lea ecx, [edx - 1]
    mov dword [0xa84c], ecx
loc_563a7:
    mov ecx, ebx
    mov eax, dword [0x216f7c]
    mov dword [0xa850], eax
loc_563b3:
    mov eax, ecx
loc_563b5:
    mov dword [0xa848], ecx
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    lea eax, [byte eax + 0]
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x2c
    mov edx, eax
    xor ebx, ebx
    mov word [ebp - 0x18], bx
    mov word [ebp - 0x1c], bx
    mov word [ebp - 0x20], bx
    xor ebx, ebx
    mov edi, dword [0xa84c]
    mov dword [ebp - 0x38], ebx
    mov dword [ebp - 0x3c], ebx
    mov dword [ebp - 0x40], ebx
    test edi, edi
    jne short loc_5640b
    cmp dword [0xa848], 0
    jne short loc_5640b
    mov eax, 0x10
    call 0x5a250
loc_5640b:
    cmp dword [0xa84c], 0
    je near loc_566de
    cmp dword [0xa848], 0
    jne near loc_566de
    mov eax, 1
    call 0x562e0
    cmp eax, 1
    jne near loc_566de
    movsx ebx, dx
    mov eax, ebx
    imul ebx, ebx, strict dword 0x623
    mov edx, 0x48ec
    call 0x51408
    add ebx, strict dword 0x8be10
    mov edx, 0x4900
    mov eax, ebx
    call 0x5144c
    mov edx, dword [ebx + 0x2f6]
    mov eax, 2
    sar edx, 0x10
    call 0x51c68
    mov eax, dword [ebx + 0x214]
    mov dword [ebp - 0x30], eax
    mov eax, dword [ebx + 0x218]
    mov esi, dword [ebx + 0x244]
    mov dword [ebp - 0x34], eax
    mov eax, dword [ebx + 0x21c]
    add eax, esi
    mov dword [ebp - 0x2c], eax
    mov eax, dword [0xa854]
    mov edi, ebx
    cmp eax, 3
    jne short loc_564c1
    call 0x50fe0
    mov edx, 4
    and eax, 7
    mov ebx, 0x7ff
    sub edx, eax
    call 0x50fe0
    and eax, strict dword 0xfff
    jmp short loc_564df
loc_564c1:
    call 0x50fe0
    mov edx, 8
    and eax, 0xf
    mov ebx, 0x1000
    sub edx, eax
    call 0x50fe0
    and eax, strict dword 0x2000
loc_564df:
    sub ebx, eax
    add edx, 2
    mov eax, ebx
    add dx, word [edi + 0x294]
    and dh, 7
    movsx ebx, dx
    add ebx, strict dword 0x200
    and dh, 7
    and ebx, strict dword 0x7ff
    movsx edx, dx
    mov esi, 0x64
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    mov ebx, dword [nosplit ebx*2 + 0x1bd566]
    sar edx, 0x10
    sar ebx, 0x10
    mov dword [ebp - 0x28], edx
    mov edx, dword [edi + 0x220]
    mov dword [ebp - 0x24], ebx
    sub esi, edx
    xor ebx, ebx
    shl esi, 0xb
    xor edx, edx
    add esi, eax
    xor eax, eax
    jmp short loc_56557
loc_56539:
    add edx, 4
    mov ecx, dword [eax + 0x20a06c]
    add eax, 0x28
    mov dword [edx + 0x21d2ac], ecx
    mov ecx, 0xfff9c000
    inc ebx
    mov dword [eax + 0x20a044], ecx
loc_56557:
    mov ecx, dword [0x217fcc]
    sar ecx, 0x10
    cmp ebx, ecx
    jl short loc_56539
    push dword 0x1000040
    lea eax, [ebp - 0x40]
    push eax
    lea eax, [ebp - 0x3c]
    push eax
    lea eax, [ebp - 0x38]
    push eax
    lea eax, [ebp - 0x1c]
    push eax
    lea eax, [ebp - 0x20]
    push eax
    lea eax, [ebp - 0x18]
    push eax
    push esi
    mov ebx, dword [ebp - 0x28]
    mov ecx, dword [ebp - 0x24]
    push ebx
    mov edx, dword [ebp - 0x34]
    mov eax, dword [ebp - 0x30]
    push ecx
    mov ecx, dword [edi + 0x298]
    mov ebx, dword [ebp - 0x2c]
    sar ecx, 0x10
    call HITSCAN
    xor edx, edx
    xor ebx, ebx
    xor eax, eax
    jmp short loc_565bc
loc_565a9:
    add ebx, 0x28
    mov ecx, dword [eax + 0x21d2b0]
    add eax, 4
    inc edx
    mov dword [ebx + 0x20a044], ecx
loc_565bc:
    mov ecx, dword [0x217fcc]
    sar ecx, 0x10
    cmp edx, ecx
    jl short loc_565a9
    cmp word [ebp - 0x18], 0
    jge short loc_565df
    mov eax, 0x4914
    call PRINT_NOTICE
    jmp near loc_566de
loc_565df:
    mov esi, dword [ebp - 0x40]
    mov edi, dword [ebp - 0x3c]
    mov ebx, dword [ebp - 0x1a]
    mov edx, dword [ebp - 0x1e]
    mov eax, dword [ebp - 0x22]
    mov ecx, dword [ebp - 0x38]
    push esi
    sar ebx, 0x10
    sar edx, 0x10
    push edi
    sar eax, 0x10
    call 0x51678
    cmp word [ebp - 0x1c], 0
    jl near loc_566d4
    mov eax, dword [ebp - 0x1e]
    mov edx, 0x4938
    sar eax, 0x10
    call 0x513b8
    mov edx, dword [ebp - 0x1e]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    shl eax, 2
    mov edx, dword [eax + 0x191372]
    sar edx, 0x10
    cmp edx, strict dword 0x8000
    jne short loc_56658
    mov eax, 0x494c
    call PRINT_NOTICE
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_56658:
    mov eax, dword [eax + 0x19137e]
    mov edx, 0x496c
    sar eax, 0x10
    call 0x514c0
    mov ebx, dword [ebp - 0x1e]
    sar ebx, 0x10
    lea eax, [ebx*4]
    sub eax, ebx
    shl eax, 2
    sub eax, ebx
    mov edx, dword [nosplit eax*4 + 0x19137e]
    sar edx, 0x10
    lea eax, [edx*4]
    add eax, edx
    cmp word [nosplit eax*8 + 0x20a08c], 0x7d0
    jne short loc_566b2
    mov eax, 0x4980
    call PRINT_NOTICE
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_566b2:
    mov edx, dword [0xa854]
    mov eax, ebx
    call 0x53854
    mov eax, dword [ebp - 0x1e]
    sar eax, 0x10
    call 0x58568
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_566d4:
    mov eax, 4
    call 0x5a250
loc_566de:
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
    mov esp, ebp
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    push ebx
    push edx
    xor eax, eax
    mov edx, 2
    call 0x562e0
    xor ebx, ebx
    mov dword [0xa854], edx
    mov dword [0xa84c], ebx
    lea esp, [ebp - 8]
    pop edx
    pop ebx
    pop ebp
    ret
    db 0x8b, 0xc0            ; mov eax, eax alignment
    push ebp
    mov ebp, esp
    mov eax, dword [0xa854]
    mov esp, ebp
    pop ebp
    ret
    push ebp
    mov ebp, esp
    push ecx
    push edx
    mov edx, dword [0xa848]
    test edx, edx
    jne short loc_56778
    mov eax, 0x4000
    call 0x5a250
    mov ecx, dword [0xa848]
    mov dword [0xa84c], edx
    test ecx, ecx
    jne short loc_56757
    mov eax, 0xa
    call 0x562e0
loc_56757:
    cmp dword [0xa854], 2
    sete al
    and eax, strict dword 0xff
    add eax, 2
    mov dword [0xa854], eax
    mov eax, 0x10
    call 0x59304
loc_56778:
    lea esp, [ebp - 8]
    pop edx
    pop ecx
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    cmp dword [0xa848], 0
    jne short loc_5679f
    cmp dword [0xa84c], 6
    je short loc_5679f
    mov eax, 0xa
    call 0x562e0
loc_5679f:
    mov esp, ebp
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
    mov edx, dword [0xa848]
    test edx, edx
    jl short loc_567bb
    cmp edx, 0xf
    jl short loc_567ca
loc_567bb:
    mov eax, 0x49a4
    call PRINT_NOTICE
    jmp near loc_56928
loc_567ca:
    test ax, ax
    jl short loc_567d8
    cmp ax, word [0xcf65c]
    jle short loc_567ec
loc_567d8:
    mov eax, 0x49c4
    call PRINT_NOTICE
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_567ec:
    movsx edx, ax
    imul edx, edx, strict dword 0x623
    cmp dword [edx + 0x8c423], 0
    jne short loc_56807
    cmp dword [edx + 0x8c427], 0
    je short loc_56857
loc_56807:
    cwde
    imul eax, eax, strict dword 0x623
    mov ecx, dword [eax + 0x8c427]
    mov edx, 0xa
    test ecx, ecx
    je short loc_56822
    mov edx, 5
loc_56822:
    mov eax, dword [0x216f7c]
    sub eax, dword [0xa9c4]
    cmp eax, edx
    jbe short loc_5687a
    mov edi, dword [0xa9c8]
    inc edi
    mov dword [0xa9c8], edi
    cmp edi, 8
    jl short loc_5684b
    xor edx, edx
    mov dword [0xa9c8], edx
loc_5684b:
    mov eax, dword [0x216f7c]
    mov dword [0xa9c4], eax
    jmp short loc_5687a
loc_56857:
    mov edi, dword [0xa9c8]
    test edi, edi
    je short loc_56869
    lea eax, [edi + 1]
    mov dword [0xa9c8], eax
loc_56869:
    cmp dword [0xa9c8], 8
    jl short loc_5687a
    xor ebx, ebx
    mov dword [0xa9c8], ebx
loc_5687a:
    cmp dword [0xa9c8], 8
    jl short loc_56897
    mov eax, 0x49e8
    call PRINT_NOTICE
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_56897:
    call 0x54d90
    mov edx, dword [0xa848]
    mov ecx, dword [0xa9c8]
    lea ebx, [edx*4]
    mov esi, dword [nosplit ecx*4 + 0xa984]
    add ebx, edx
    mov edi, dword [nosplit ecx*4 + 0xa9a4]
    shl ebx, 2
    mov ecx, dword [0x215c84]
    mov eax, dword [ebx + 0xa860]
    push ecx
    add eax, esi
    mov esi, dword [0x215c8c]
    mov edx, dword [ebx + 0xa864]
    push esi
    add edx, edi
    mov edi, dword [0x215c88]
    push edi
    mov ecx, dword [0x215c90]
    push ecx
    push byte 0xa
    push byte 0
    shl eax, 0x10
    mov esi, dword [ebx + 0xa85c]
    push byte 0
    shl edx, 0x10
    push esi
    mov ebx, 0xa000
    xor ecx, ecx
    call ROTATE_SPRITE
    mov edx, dword [0xa848]
    lea eax, [edx*4]
    add eax, edx
    mov eax, dword [nosplit eax*4 + 0xa868]
    call 0x562e0
loc_56928:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    times 14 db 0    ; Alignment
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    mov ebx, eax
    test eax, eax
    jl short loc_56952
    cmp eax, 7
    jl short loc_56965
loc_56952:
    mov eax, 0x4a14
    mov edx, ebx
    call LOG_NUMBER
    xor eax, eax
    jmp near loc_56a11
loc_56965:
    mov edx, dword [0xa9cc]
    cmp eax, edx
    je near loc_56a11
    lea eax, [edx*4]
    add edx, eax
    shl edx, 2
    mov eax, dword [0x216f7c]
    mov ecx, dword [0xa9d4]
    mov esi, dword [edx + 0xa9dc]
    sub eax, ecx
    cmp eax, esi
    jbe near loc_56a0c
    mov eax, dword [0xa9cc]
    cmp eax, 4
    jb short loc_569ad
    jbe short loc_569b4
    cmp eax, 6
    je short loc_569e9
    jmp short loc_569fc
loc_569ad:
    cmp eax, 2
    je short loc_569f5
    jmp short loc_569fc
loc_569b4:
    mov eax, dword [0xcf65c]
    mov edx, 0x4a2c
    sar eax, 0x10
    call 0x51408
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, dword [eax + 0x8c106]
    mov eax, 7
    sar edx, 0x10
    call 0x51c68
    jmp short loc_569fc
loc_569e9:
    mov dword [0xa9d0], 1
    jmp short loc_569fc
loc_569f5:
    xor eax, eax
    mov dword [0xa9d0], eax
loc_569fc:
    mov dword [0xa9cc], ebx
    mov eax, dword [0x216f7c]
    mov dword [0xa9d4], eax
loc_56a0c:
    mov eax, dword [0xa9cc]
loc_56a11:
    lea esp, [ebp - 0x10]
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    db 0x8b, 0xc0            ; mov eax, eax alignment

bow_fire:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    mov edx, eax
    cmp dword [0xa9d0], 0
    jne short loc_56a46
    mov ecx, dword [0xa9cc]
    cmp ecx, 1
    je short loc_56a3c
    test ecx, ecx
    jne short loc_56a46
loc_56a3c:
    mov eax, 0x10
    call 0x5a250
loc_56a46:
    cmp dword [0xa9d0], 0
    je short loc_56aa8
    cmp dword [0xa9cc], 1
    jne short loc_56aa8
    mov eax, 2
    call 0x56940
    cmp eax, 2
    jne short loc_56aa8
    movsx ebx, dx
    mov eax, ebx
    imul ecx, ebx, strict dword 0x623
    mov edx, 0x4a40
    call 0x51408
    add ecx, strict dword 0x8be10
    mov edx, 0x4a50
    mov eax, ecx
    call 0x5144c
    mov edx, dword [ecx + 0x2f6]
    mov eax, 8
    sar edx, 0x10
    call 0x51c68
    mov eax, ebx
    call 0x588d0
loc_56aa8:
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    push ebp
    mov ebp, esp
    mov esp, ebp
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    push edx
    xor eax, eax
    xor edx, edx
    call 0x56940
    mov dword [0xa9d8], edx
    mov dword [0xa9d0], edx
    lea esp, [ebp - 4]
    pop edx
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    mov eax, dword [0xa9d8]
    mov esp, ebp
    pop ebp
    ret
    push ebp
    mov ebp, esp
    push ecx
    push edx
    mov edx, dword [0xa9cc]
    test edx, edx
    jne short loc_56b35
    mov eax, 0x4000
    call 0x5a250
    mov ecx, dword [0xa9cc]
    mov dword [0xa9d0], edx
    test ecx, ecx
    jne short loc_56b17
    mov eax, 4
    call 0x56940
loc_56b17:
    cmp dword [0xa9d8], 0
    sete al
    and eax, strict dword 0xff
    mov dword [0xa9d8], eax
    mov eax, 0x10
    call 0x59304
loc_56b35:
    lea esp, [ebp - 8]
    pop edx
    pop ecx
    pop ebp
    ret
    push ebp
    mov ebp, esp
    cmp dword [0xa9cc], 0
    jne short loc_56b5b
    cmp dword [0xa9d0], 1
    je short loc_56b5b
    mov eax, 4
    call 0x56940
loc_56b5b:
    mov esp, ebp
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
    mov edx, dword [0xa9cc]
    test edx, edx
    jl short loc_56b77
    cmp edx, 7
    jl short loc_56b86
loc_56b77:
    mov eax, 0x4a60
    call PRINT_NOTICE
    jmp near loc_56ce4
loc_56b86:
    test ax, ax
    jl short loc_56b94
    cmp ax, word [0xcf65c]
    jle short loc_56ba8
loc_56b94:
    mov eax, 0x4a7c
    call PRINT_NOTICE
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_56ba8:
    movsx edx, ax
    imul edx, edx, strict dword 0x623
    cmp dword [edx + 0x8c423], 0
    jne short loc_56bc3
    cmp dword [edx + 0x8c427], 0
    je short loc_56c13
loc_56bc3:
    cwde
    imul eax, eax, strict dword 0x623
    mov ecx, dword [eax + 0x8c427]
    mov edx, 0xa
    test ecx, ecx
    je short loc_56bde
    mov edx, 5
loc_56bde:
    mov eax, dword [0x216f7c]
    sub eax, dword [0xaaa8]
    cmp eax, edx
    jbe short loc_56c36
    mov edi, dword [0xaaac]
    inc edi
    mov dword [0xaaac], edi
    cmp edi, 8
    jl short loc_56c07
    xor edx, edx
    mov dword [0xaaac], edx
loc_56c07:
    mov eax, dword [0x216f7c]
    mov dword [0xaaa8], eax
    jmp short loc_56c36
loc_56c13:
    mov edi, dword [0xaaac]
    test edi, edi
    je short loc_56c25
    lea eax, [edi + 1]
    mov dword [0xaaac], eax
loc_56c25:
    cmp dword [0xaaac], 8
    jl short loc_56c36
    xor ebx, ebx
    mov dword [0xaaac], ebx
loc_56c36:
    cmp dword [0xaaac], 8
    jl short loc_56c53
    mov eax, 0x4a9c
    call PRINT_NOTICE
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_56c53:
    call 0x54d90
    mov edx, dword [0xa9cc]
    mov ecx, dword [0xaaac]
    lea ebx, [edx*4]
    mov esi, dword [nosplit ecx*4 + 0xaa68]
    add ebx, edx
    mov edi, dword [nosplit ecx*4 + 0xaa88]
    shl ebx, 2
    mov ecx, dword [0x215c84]
    mov eax, dword [ebx + 0xa9e4]
    push ecx
    add eax, esi
    mov esi, dword [0x215c8c]
    mov edx, dword [ebx + 0xa9e8]
    push esi
    add edx, edi
    mov edi, dword [0x215c88]
    push edi
    mov ecx, dword [0x215c90]
    push ecx
    push byte 0xa
    push byte 0
    shl eax, 0x10
    mov esi, dword [ebx + 0xa9e0]
    push byte 0
    shl edx, 0x10
    push esi
    mov ebx, 0xa000
    xor ecx, ecx
    call ROTATE_SPRITE
    mov edx, dword [0xa9cc]
    lea eax, [edx*4]
    add eax, edx
    mov eax, dword [nosplit eax*4 + 0xa9ec]
    call 0x56940
loc_56ce4:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    times 2 db 0    ; Alignment
    push ebp
    mov ebp, esp
    push edx
    test eax, eax
    jl short loc_56d05
    mov edx, dword [0x217fcc]
    sar edx, 0x10
    cmp eax, edx
    jl short loc_56d09
loc_56d05:
    xor eax, eax
    jmp short loc_56d0e
loc_56d09:
    mov eax, 1
loc_56d0e:
    lea esp, [ebp - 4]
    pop edx
    pop ebp
    ret
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x18
    mov eax, dword [0xbf560]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, 0x4ac8
    add eax, strict dword 0x8be10
    call 0x5144c
    mov eax, dword [0xbf560]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, 0x8be10
    add edx, eax
    mov eax, dword [0x2175cc]
    sar eax, 0x10
    mov dword [ebp - 0x24], edx
    mov dword [ebp - 0x2c], eax
    test eax, eax
    jl near loc_56e9b
loc_56d67:
    mov eax, dword [ebp - 0x2c]
    mov eax, dword [nosplit eax*2 + 0x18cf66]
    sar eax, 0x10
    mov ecx, dword [ebp - 0x2c]
    mov dword [ebp - 0x20], eax
    imul eax, ecx, 0x2c
    mov edx, 0x191368
    add edx, eax
    mov esi, dword [edx + 8]
    mov dword [ebp - 0x1c], edx
    add esi, strict dword 0x300
    mov ax, word [edx + 0x18]
    mov dword [edx + 8], esi
    test ax, ax
    jl short loc_56da5
    cmp ax, word [0x217fce]
    jl short loc_56daf
loc_56da5:
    mov eax, 0x4ad4
    jmp near loc_56e88
loc_56daf:
    movsx edx, ax
    imul edx, edx, 0x28
    mov eax, dword [ebp - 0x1c]
    mov eax, dword [eax + 8]
    cmp eax, dword [edx + 0x20a070]
    jle near loc_56e8d
    mov edx, dword [ebp - 0x24]
    call 0x50fe0
    and eax, strict dword 0x3fff
    add eax, dword [edx + 0x214]
    lea edi, [eax - 0x2000]
    call 0x50fe0
    and eax, strict dword 0x3fff
    add eax, dword [edx + 0x218]
    mov ebx, 0xffffffff
    lea esi, [eax - 0x2000]
    mov word [ebp - 0x18], bx
    mov eax, 0xfffe7000
    xor ecx, ecx
    mov dword [ebp - 0x28], eax
    jmp short loc_56e3e
loc_56e0b:
    mov ebx, ecx
    mov edx, esi
    mov eax, edi
    call 0x3b442
    test eax, eax
    je short loc_56e3d
    test ecx, ecx
    jl short loc_56e2a
    mov eax, dword [0x217fcc]
    sar eax, 0x10
    cmp ecx, eax
    jl short loc_56e2e
loc_56e2a:
    xor eax, eax
    jmp short loc_56e33
loc_56e2e:
    mov eax, 1
loc_56e33:
    test eax, eax
    je short loc_56e3d
    mov word [ebp - 0x18], cx
    jmp short loc_56e4a
loc_56e3d:
    inc ecx
loc_56e3e:
    mov eax, dword [0x217fcc]
    sar eax, 0x10
    cmp ecx, eax
    jl short loc_56e0b
loc_56e4a:
    mov ecx, dword [ebp - 0x18]
    test cx, cx
    jl short loc_56e8d
    cmp cx, word [0x217fce]
    jge short loc_56e8d
    mov eax, dword [ebp - 0x1c]
    mov dword [eax], edi
    mov edx, dword [ebp - 0x1c]
    mov dword [eax + 4], esi
    mov eax, dword [ebp - 0x28]
    mov dword [edx + 8], eax
    mov edx, dword [ebp - 0x1a]
    mov eax, dword [ebp - 0x2c]
    sar edx, 0x10
    call CHANGE_SPRITE_SECT
    mov eax, dword [ebp - 0x1c]
    cmp cx, word [eax + 0x18]
    je short loc_56e8d
    mov eax, 0x4af4
loc_56e88:
    call PRINT_NOTICE
loc_56e8d:
    mov eax, dword [ebp - 0x20]
    mov dword [ebp - 0x2c], eax
    test eax, eax
    jge near loc_56d67
loc_56e9b:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    lea eax, [byte eax + 0]
    push ebp
    mov ebp, esp
    call 0x56d14
    mov esp, ebp
    pop ebp
    ret
    times 12 db 0    ; Alignment
    push ebp
    mov ebp, esp
    push edx
    mov ax, word [0x2175d0]
    test ax, ax
    jl short loc_56ee9
loc_56ecf:
    movsx edx, ax
    mov ax, word [nosplit edx*2 + 0x18cf68]
    imul edx, edx, 0x2c
    inc word [edx + 0x191392]
    test ax, ax
    jge short loc_56ecf
loc_56ee9:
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
    mov ecx, 0xffffffff
    mov ax, word [0x2175d0]
    xor esi, esi
    test ax, ax
    jl short loc_56f52
loc_56f0a:
    movsx edx, ax
    mov bx, word [nosplit edx*2 + 0x18cf68]
    imul edx, edx, 0x2c
    mov di, word [edx + 0x191392]
    cmp cx, di
    jge short loc_56f28
    mov ecx, edi
    mov esi, eax
loc_56f28:
    movsx edx, ax
    imul edx, edx, 0x2c
    mov edx, dword [edx + 0x191390]
    mov edi, dword [0xaab8]
    sar edx, 0x10
    cmp edx, edi
    jle short loc_56f4b
    mov eax, 0x4b0c
    call LOG_NUMBER
loc_56f4b:
    mov eax, ebx
    test bx, bx
    jge short loc_56f0a
loc_56f52:
    mov eax, esi
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    db 0x8b, 0xc0            ; mov eax, eax alignment
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x1c
    mov word [ebp - 0x1c], ax
    xor edx, edx
    mov dword [ebp - 0x24], edx
    mov dword [ebp - 0x28], edx
    mov dword [ebp - 0x2c], edx
    mov dword [ebp - 0x30], edx
    mov edx, dword [ebp - 0x1e]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    mov edi, 0x191368
    shl eax, 2
    mov edx, dword [0xaab8]
    add edi, eax
    cmp edx, dword [0xaab0]
    jle short loc_56fef
    mov eax, dword [edi + 0x16]
    xor edx, edx
    sar eax, 0x10
    call INSERT_SPRITE
    mov word [ebp - 0x18], ax
    test ax, ax
    jl short loc_56fc5
    cmp ax, strict word 0x1000
    jl short loc_56fe7
loc_56fc5:
    mov eax, 0x4b38
    call PRINT_NOTICE
    mov eax, dword [0xaab0]
    mov dword [0xaab8], eax
    mov edx, eax
    mov eax, 0x4b60
    call LOG_NUMBER
    jmp short loc_57012
loc_56fe7:
    inc dword [0xaab0]
    jmp short loc_57012
loc_56fef:
    call 0x56ef0
    mov word [ebp - 0x18], ax
    test ax, ax
    jl short loc_57003
    cmp ax, strict word 0x1000
    jl short loc_57012
loc_57003:
    mov eax, 0x4b84
    call PRINT_NOTICE
    jmp near loc_57136
loc_57012:
    mov ax, word [0x2175d0]
    test ax, ax
    jl short loc_57037
loc_5701d:
    movsx edx, ax
    mov ax, word [nosplit edx*2 + 0x18cf68]
    imul edx, edx, 0x2c
    inc word [edx + 0x191392]
    test ax, ax
    jge short loc_5701d
loc_57037:
    mov edx, dword [ebp - 0x1a]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    mov esi, 0x191368
    shl eax, 2
    add esi, eax
    mov edx, 0x4bb0
    mov eax, esi
    call 0x513e4
    push dword 0x10001
    push dword 0x80
    lea eax, [ebp - 0x30]
    push eax
    lea eax, [ebp - 0x2c]
    mov ecx, dword [edi + 0x16]
    push eax
    lea eax, [ebp - 0x28]
    mov ebx, dword [edi + 8]
    push eax
    lea eax, [ebp - 0x24]
    mov edx, dword [edi + 4]
    push eax
    sar ecx, 0x10
    mov eax, dword [edi]
    call 0x46fb4
    mov edx, dword [edi + 0x16]
    sar edx, 0x10
    lea eax, [edx*4]
    add edx, eax
    shl edx, 3
    mov eax, dword [ebp - 0x2c]
    mov ecx, dword [edx + 0x20a070]
    cmp eax, ecx
    jge short loc_570b3
    lea eax, [ecx - 8]
    mov dword [ebp - 0x2c], eax
loc_570b3:
    mov eax, dword [ebp - 0x1a]
    mov ecx, dword [ebp - 0x2c]
    mov ebx, dword [edi + 4]
    sar eax, 0x10
    mov edx, dword [edi]
    mov dword [ebp - 0x20], eax
    call 0x40b6d
    mov edx, 0x322
    mov eax, dword [ebp - 0x20]
    call 0x41158
    mov ax, word [edi + 0x1c]
    mov word [esi + 0xc], 0x20
    mov word [esi + 0x2a], 0
    mov word [esi + 0x1c], ax
    mov eax, dword [ebp - 0x1c]
    mov edi, dword [0xbffeb]
    mov word [esi + 0x1e], ax
    cmp edi, 3
    setne al
    mov byte [esi + 0x11], 0
    mov byte [esi + 0x16], 0
    mov byte [esi + 0x17], 0
    mov word [esi + 0x20], 0
    mov word [esi + 0x22], 0
    mov word [esi + 0x24], 0
    mov byte [esi + 0x10], 0xe4
    mov byte [esi + 0x14], 0xe
    mov byte [esi + 0x15], 0x12
    xor ah, ah
    mov byte [esi + 0x12], 0x20
    add eax, strict dword 0x1ba8
    mov word [esi + 0xe], ax
loc_57136:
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
    push edx
    mov ax, word [0x2175d4]
    test ax, ax
    jl short loc_57169
loc_5714f:
    movsx edx, ax
    mov ax, word [nosplit edx*2 + 0x18cf68]
    imul edx, edx, 0x2c
    inc word [edx + 0x191392]
    test ax, ax
    jge short loc_5714f
loc_57169:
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
    mov ecx, 0xffffffff
    mov ax, word [0x2175d4]
    xor esi, esi
    test ax, ax
    jl short loc_571d2
loc_5718a:
    movsx edx, ax
    mov bx, word [nosplit edx*2 + 0x18cf68]
    imul edx, edx, 0x2c
    mov di, word [edx + 0x191392]
    cmp cx, di
    jge short loc_571a8
    mov ecx, edi
    mov esi, eax
loc_571a8:
    movsx edx, ax
    imul edx, edx, 0x2c
    mov edx, dword [edx + 0x191390]
    mov edi, dword [0xaac4]
    sar edx, 0x10
    cmp edx, edi
    jle short loc_571cb
    mov eax, 0x4bc4
    call LOG_NUMBER
loc_571cb:
    mov eax, ebx
    test bx, bx
    jge short loc_5718a
loc_571d2:
    mov eax, esi
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    db 0x8b, 0xc0            ; mov eax, eax alignment
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x1c
    mov word [ebp - 0x1c], ax
    xor edx, edx
    mov dword [ebp - 0x24], edx
    mov dword [ebp - 0x28], edx
    mov dword [ebp - 0x2c], edx
    mov dword [ebp - 0x30], edx
    mov edx, dword [ebp - 0x1e]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    mov edi, 0x191368
    shl eax, 2
    mov edx, dword [0xaac4]
    add edi, eax
    cmp edx, dword [0xaabc]
    jle short loc_5726f
    mov eax, dword [edi + 0x16]
    xor edx, edx
    sar eax, 0x10
    call INSERT_SPRITE
    mov word [ebp - 0x18], ax
    test ax, ax
    jl short loc_57245
    cmp ax, strict word 0x1000
    jl short loc_57267
loc_57245:
    mov eax, 0x4bf0
    call PRINT_NOTICE
    mov eax, dword [0xaabc]
    mov dword [0xaac4], eax
    mov edx, eax
    mov eax, 0x4c18
    call LOG_NUMBER
    jmp short loc_57292
loc_57267:
    inc dword [0xaabc]
    jmp short loc_57292
loc_5726f:
    call 0x57170
    mov word [ebp - 0x18], ax
    test ax, ax
    jl short loc_57283
    cmp ax, strict word 0x1000
    jl short loc_57292
loc_57283:
    mov eax, 0x4c3c
    call PRINT_NOTICE
    jmp near loc_573b6
loc_57292:
    mov ax, word [0x2175d4]
    test ax, ax
    jl short loc_572b7
loc_5729d:
    movsx edx, ax
    mov ax, word [nosplit edx*2 + 0x18cf68]
    imul edx, edx, 0x2c
    inc word [edx + 0x191392]
    test ax, ax
    jge short loc_5729d
loc_572b7:
    mov edx, dword [ebp - 0x1a]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    mov esi, 0x191368
    shl eax, 2
    add esi, eax
    mov edx, 0x4c68
    mov eax, esi
    call 0x513e4
    push dword 0x10001
    push dword 0x80
    lea eax, [ebp - 0x30]
    push eax
    lea eax, [ebp - 0x2c]
    mov ecx, dword [edi + 0x16]
    push eax
    lea eax, [ebp - 0x28]
    mov ebx, dword [edi + 8]
    push eax
    lea eax, [ebp - 0x24]
    mov edx, dword [edi + 4]
    push eax
    sar ecx, 0x10
    mov eax, dword [edi]
    call 0x46fb4
    mov edx, dword [edi + 0x16]
    sar edx, 0x10
    lea eax, [edx*4]
    add edx, eax
    shl edx, 3
    mov eax, dword [ebp - 0x2c]
    mov ecx, dword [edx + 0x20a070]
    cmp eax, ecx
    jge short loc_57333
    lea eax, [ecx - 8]
    mov dword [ebp - 0x2c], eax
loc_57333:
    mov eax, dword [ebp - 0x1a]
    mov ecx, dword [ebp - 0x2c]
    mov ebx, dword [edi + 4]
    sar eax, 0x10
    mov edx, dword [edi]
    mov dword [ebp - 0x20], eax
    call 0x40b6d
    mov edx, 0x324
    mov eax, dword [ebp - 0x20]
    call 0x41158
    mov ax, word [edi + 0x1c]
    mov word [esi + 0xc], 0x20
    mov word [esi + 0x2a], 0
    mov word [esi + 0x1c], ax
    mov eax, dword [ebp - 0x1c]
    mov edi, dword [0xbffeb]
    mov word [esi + 0x1e], ax
    cmp edi, 3
    setne al
    mov byte [esi + 0x11], 0
    mov byte [esi + 0x16], 0
    mov byte [esi + 0x17], 0
    mov word [esi + 0x20], 0
    mov word [esi + 0x22], 0
    mov word [esi + 0x24], 0
    mov byte [esi + 0x10], 0xe4
    mov byte [esi + 0x14], 0xe
    mov byte [esi + 0x15], 0x12
    xor ah, ah
    mov byte [esi + 0x12], 0x20
    add eax, strict dword 0x1bac
    mov word [esi + 0xe], ax
loc_573b6:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

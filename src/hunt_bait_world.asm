bits 32
org 0x593ea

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
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x14
    mov word [ebp - 0x18], ax
    mov ebx, dword [ebp - 0x1a]
    sar ebx, 0x10
    mov edx, 0x5038
    mov eax, ebx
    call 0x513b8
    lea eax, [ebx*4]
    sub eax, ebx
    shl eax, 2
    sub eax, ebx
    shl eax, 2
    mov edx, 0x504c
    add eax, strict dword 0x191368
    mov ecx, 0x12c00
    call 0x513e4
    mov ebx, dword [0x2175e0]
    mov edx, 0xffffffff
    sar ebx, 0x10
    mov word [ebp - 0x1c], dx
    test ebx, ebx
    jl near loc_59591
loc_5944c:
    movsx esi, bx
    imul edi, ebx, 0x2c
    mov eax, dword [nosplit ebx*2 + 0x18cf66]
    sar eax, 0x10
    mov edx, 0x5060
    mov dword [ebp - 0x20], eax
    mov eax, esi
    call 0x513b8
    cmp word [edi + 0x191392], 0
    jle near loc_59586
    cmp word [edi + 0x191376], 0x1ba1
    jne short loc_594d9
    mov eax, dword [ebp - 0x1a]
    sar eax, 0x10
    mov edx, esi
    mov dword [ebp - 0x24], eax
    call 0x59350
    test eax, eax
    je short loc_594d9
    imul esi, dword [ebp - 0x24], 0x2c
    mov eax, dword [edi + 0x191368]
    mov edx, dword [esi + 0x191368]
    sub edx, eax
    mov eax, edx
    test eax, eax
    jns short loc_594b2
    neg eax
loc_594b2:
    mov dword [ebp - 0x28], eax
    mov eax, dword [esi + 0x19136c]
    sub eax, dword [edi + 0x19136c]
    mov edi, dword [ebp - 0x28]
    test eax, eax
    jns short loc_594ca
    neg eax
loc_594ca:
    add eax, edi
    cmp eax, ecx
    jge near loc_59586
    jmp near loc_59580
loc_594d9:
    imul edx, ebx, 0x2c
    cmp word [edx + 0x191376], 0x1ba0
    jne short loc_5953d
    call 0x50fe0
    and eax, strict dword 0xff
    cmp eax, 0x20
    jle near loc_59586
    mov eax, dword [ebp - 0x1a]
    sar eax, 0x10
    imul eax, eax, 0x2c
    mov edi, dword [edx + 0x191368]
    mov dword [ebp - 0x28], eax
    mov eax, dword [eax + 0x191368]
    sub eax, edi
    mov esi, dword [ebp - 0x28]
    test eax, eax
    jns short loc_5951d
    neg eax
loc_5951d:
    mov edi, eax
    mov esi, dword [esi + 0x19136c]
    mov eax, dword [edx + 0x19136c]
    sub esi, eax
    mov eax, esi
    test eax, eax
    jns short loc_59535
    neg eax
loc_59535:
    add eax, edi
    cmp eax, ecx
    jge short loc_59586
    jmp short loc_59580
loc_5953d:
    mov eax, dword [ebp - 0x1a]
    sar eax, 0x10
    imul eax, eax, 0x2c
    mov dword [ebp - 0x28], eax
    mov esi, dword [eax + 0x191368]
    mov eax, dword [edx + 0x191368]
    sub esi, eax
    mov eax, esi
    mov esi, dword [ebp - 0x28]
    test eax, eax
    jns short loc_59562
    neg eax
loc_59562:
    mov edi, eax
    mov esi, dword [esi + 0x19136c]
    mov eax, dword [edx + 0x19136c]
    sub esi, eax
    mov eax, esi
    test eax, eax
    jns short loc_5957a
    neg eax
loc_5957a:
    add eax, edi
    cmp eax, ecx
    jge short loc_59586
loc_59580:
    mov ecx, eax
    mov word [ebp - 0x1c], bx
loc_59586:
    mov ebx, dword [ebp - 0x20]
    test ebx, ebx
    jge near loc_5944c
loc_59591:
    cmp ecx, strict dword 0x12c00
    jge short loc_59605
    mov ebx, dword [ebp - 0x1e]
    sar ebx, 0x10
    cmp ebx, -1
    je short loc_59605
    mov edx, 0x5074
    mov eax, ebx
    lea ecx, [ebx*4]
    call 0x513b8
    sub ecx, ebx
    mov edx, dword [ebp - 0x1a]
    shl ecx, 2
    sar edx, 0x10
    sub ecx, ebx
    lea ebx, [edx*4]
    sub ebx, edx
    shl ebx, 2
    shl ecx, 2
    sub ebx, edx
    mov eax, dword [ecx + 0x191368]
    shl ebx, 2
    mov edx, dword [ecx + 0x19136c]
    mov esi, dword [ebx + 0x19136c]
    mov edi, dword [ebx + 0x191368]
    sub edx, esi
    sub eax, edi
    call 0x3b4fc
    and ah, 7
    mov word [ebx + 0x191384], ax
    jmp short loc_5962b
loc_59605:
    call 0x50fe0
    mov edx, dword [ebp - 0x1a]
    and ah, 7
    sar edx, 0x10
    mov ebx, eax
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    mov word [nosplit eax*4 + 0x191384], bx
loc_5962b:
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
    sub esp, 0x1c
    xor edx, edx
    mov edi, dword [0x2175e0]
    mov dword [ebp - 0x1c], edx
    mov dword [ebp - 0x20], edx
    mov dword [ebp - 0x24], edx
    sar edi, 0x10
    mov dword [ebp - 0x28], edx
    test edi, edi
    jl near loc_59721
loc_59662:
    movsx eax, di
    imul ebx, edi, 0x2c
    mov edx, 0x5088
    add ebx, strict dword 0x191368
    mov ecx, dword [nosplit edi*2 + 0x18cf66]
    call 0x513b8
    mov dx, word [ebx + 0x18]
    sar ecx, 0x10
    test dx, dx
    jl short loc_59694
    cmp dx, word [0x217fce]
    jl short loc_596ad
loc_59694:
    mov edx, dword [ebx + 0x16]
    mov eax, 0x509c
    sar edx, 0x10
    call LOG_NUMBER
    mov eax, edi
    call 0x40ecd
    jmp short loc_596ff
loc_596ad:
    mov edx, dword [ebx + 0x16]
    sar edx, 0x10
    imul edx, edx, 0x28
    cmp word [edx + 0x20a08c], 0x7d3
    jne short loc_596ff
    mov ax, word [ebx + 0x24]
    test ax, ax
    jl short loc_596d0
    cmp ax, strict word 0x20
    jl short loc_596d8
loc_596d0:
    mov word [ebx + 0x24], 0
    jmp short loc_596ff
loc_596d8:
    mov edx, dword [edx + 0x20a070]
    mov eax, dword [ebx + 0x22]
    mov di, word [ebx + 0x24]
    sar eax, 0x10
    add edx, strict dword 0x100
    mov eax, dword [nosplit eax*4 + 0xab24]
    inc edi
    add edx, eax
    mov word [ebx + 0x24], di
    mov dword [ebx + 8], edx
loc_596ff:
    cmp word [ebx + 0xe], 0x1ba1
    jne short loc_59717
    mov dx, word [ebx + 0x2a]
    test dx, dx
    jle short loc_59717
    mov esi, edx
    dec esi
    mov word [ebx + 0x2a], si
loc_59717:
    mov edi, ecx
    test ecx, ecx
    jge near loc_59662
loc_59721:
    mov edi, dword [0x2175de]
    sar edi, 0x10
    test edi, edi
    jl near loc_598b3
loc_59732:
    mov eax, dword [nosplit edi*2 + 0x18cf66]
    sar eax, 0x10
    mov dword [ebp - 0x30], eax
    movsx eax, di
    mov edx, 0x50bc
    mov dword [ebp - 0x18], eax
    call 0x513b8
    imul eax, edi, 0x2c
    mov esi, 0x191368
    add esi, eax
    mov dword [ebp - 0x2c], eax
    mov ax, word [esi + 0x18]
    test ax, ax
    jl short loc_5976e
    cmp ax, word [0x217fce]
    jl short loc_5978a
loc_5976e:
    mov edx, dword [esi + 0x16]
    mov eax, 0x50d0
    sar edx, 0x10
    call LOG_NUMBER
    mov eax, edi
    call 0x40ecd
    jmp near loc_598a8
loc_5978a:
    push dword 0x1000040
    mov eax, dword [ebp - 0x18]
    mov ebx, dword [esi + 0x20]
    mov edx, dword [esi + 0x1e]
    xor ecx, ecx
    sar ebx, 0x10
    sar edx, 0x10
    call 0x24024
    push dword 0x10001
    push byte 0x20
    lea eax, [ebp - 0x28]
    push eax
    lea eax, [ebp - 0x24]
    mov ecx, dword [esi + 0x16]
    push eax
    lea eax, [ebp - 0x20]
    mov ebx, dword [esi + 8]
    push eax
    lea eax, [ebp - 0x1c]
    mov edx, dword [esi + 4]
    push eax
    sar ecx, 0x10
    mov eax, dword [esi]
    call 0x46fb4
    mov ebx, dword [ebp - 0x24]
    mov edx, dword [ebp - 0x2c]
    lea eax, [ebx - 0x800]
    mov ecx, dword [edx + 0x191370]
    cmp eax, ecx
    jge near loc_59885
    mov edx, 0x32b
    mov eax, edi
    call 0x41158
    mov word [esi + 0x2a], 0x2580
    mov dword [esi + 8], ebx
    mov bx, word [esi + 0xe]
    mov word [esi + 0x24], 0
    cmp bx, 0x1ba0
    jne near loc_598a8
    mov eax, dword [0xcf65c]
    mov edx, 0x50ec
    sar eax, 0x10
    mov word [esi + 0xc], 1
    call 0x51408
    mov eax, dword [esi + 0x16]
    sar eax, 0x10
    imul eax, eax, 0x28
    cmp word [eax + 0x20a08c], 0x7d3
    jne short loc_59862
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, dword [eax + 0x8c106]
    mov eax, 0x5a
    sar edx, 0x10
    call 0x51c68
    jmp short loc_598a8
loc_59862:
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, dword [eax + 0x8c106]
    mov eax, 0x59
    sar edx, 0x10
    call 0x51c68
    jmp short loc_598a8
loc_59885:
    mov eax, dword [edx + 0x19138a]
    sar eax, 0x10
    lea esi, [ecx + eax]
    mov dword [edx + 0x191370], esi
    mov eax, edx
    mov dl, byte [edx + 0x19138d]
    add dl, 2
    mov byte [eax + 0x19138d], dl
loc_598a8:
    mov edi, dword [ebp - 0x30]
    test edi, edi
    jge near loc_59732
loc_598b3:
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
    push esi
    push edi
    sub esp, 4
    mov esi, edx
    mov ebx, dword [0x216f7c]
    sub ebx, dword [0xab20]
    cmp ebx, 0x78
    jb near loc_59b38
    cmp dword [0xaba4], 0
    jne short loc_59907
    cwde
    imul eax, eax, strict dword 0x623
    mov edx, 0x8be10
    add edx, eax
    mov eax, 0x95
    call 0x14e68
    jmp near loc_59b38
loc_59907:
    cmp esi, 3
    jg near loc_59b38
    movsx ebx, ax
    mov eax, ebx
    imul edi, ebx, strict dword 0x623
    mov edx, 0x5100
    mov ecx, 0x8be10
    call 0x51408
    add ecx, edi
    mov edx, 0x5114
    mov eax, ecx
    call 0x5144c
    mov dx, word [ecx + 0x29a]
    mov ebx, ecx
    test dx, dx
    jl short loc_59951
    mov eax, edx
    cmp ax, word [0x217fce]
    jl short loc_5996d
loc_59951:
    mov edx, dword [ebx + 0x298]
    mov eax, 0x5128
    sar edx, 0x10
    call LOG_NUMBER
    lea esp, [ebp - 0x10]
    pop edi
    pop esi
    pop ecx
    pop ebx
    pop ebp
    ret
loc_5996d:
    mov eax, dword [ecx + 0x298]
    mov edx, 0x32a
    sar eax, 0x10
    call INSERT_SPRITE
    test ax, ax
    jl short loc_5998b
    cmp ax, strict word 0x1000
    jl short loc_5999e
loc_5998b:
    mov eax, 0x514c
    call PRINT_NOTICE
    lea esp, [ebp - 0x10]
    pop edi
    pop esi
    pop ecx
    pop ebx
    pop ebp
    ret
loc_5999e:
    cwde
    lea ebx, [eax*4]
    sub ebx, eax
    shl ebx, 2
    sub ebx, eax
    shl ebx, 2
    add ebx, strict dword 0x191368
    jne short loc_599cb
    mov eax, 0x5170
    call PRINT_NOTICE
    lea esp, [ebp - 0x10]
    pop edi
    pop esi
    pop ecx
    pop ebx
    pop ebp
    ret
loc_599cb:
    mov edx, dword [ecx + 0x292]
    sar edx, 0x10
    add edx, strict dword 0x200
    and edx, strict dword 0x7ff
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    sar edx, 0x10
    mov eax, dword [ecx + 0x214]
    sar edx, 7
    add eax, edx
    mov dword [ebx], eax
    mov ax, word [ecx + 0x294]
    and ah, 7
    cwde
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    sar eax, 0x10
    mov edx, eax
    sar edx, 7
    mov eax, dword [ecx + 0x218]
    add eax, edx
    mov dword [ebx + 4], eax
    mov eax, dword [ecx + 0x21c]
    add eax, strict dword 0x1000
    mov dword [ebx + 8], eax
    mov ax, word [ecx + 0x294]
    and ah, 7
    mov word [ebx + 0x1c], ax
    mov eax, dword [ecx + 0x292]
    sar eax, 0x10
    add eax, strict dword 0x200
    and eax, strict dword 0x7ff
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    sar eax, 0x10
    mov edx, eax
    shl eax, 2
    add eax, edx
    sar eax, 8
    mov word [ebx + 0x20], ax
    mov ax, word [ecx + 0x294]
    and ah, 7
    cwde
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    sar eax, 0x10
    mov dword [ebp - 0x14], eax
    mov edx, dword [ebp - 0x14]
    shl eax, 2
    add eax, edx
    sar eax, 8
    mov word [ebx + 0x22], ax
    mov eax, 0x50
    sub ax, word [ecx + 0x220]
    shl eax, 6
    mov word [ebx + 0x24], ax
    test esi, esi
    jne short loc_59abb
    mov eax, 0x92
    mov word [ebx + 0xe], 0x1ba0
    mov edx, ecx
    mov word [ebx + 0xc], 0
    call 0x14e68
    jmp short loc_59aef
loc_59abb:
    mov word [ebx + 0xc], 0
    mov ah, byte [ebx + 0xd]
    or ah, 0x80
    mov edx, ecx
    mov byte [ebx + 0xd], ah
    mov eax, 0x94
    mov word [ebx + 0xe], 0x1ba1
    call 0x14e68
    mov edx, dword [edi + 0x8c106]
    mov eax, 0x58
    sar edx, 0x10
    call 0x51c68
loc_59aef:
    mov word [ebx + 0x1e], 0
    mov byte [ebx + 0x12], 4
    mov byte [ebx + 0x14], 0xa
    mov byte [ebx + 0x15], 0xa
    mov byte [ebx + 0x10], 0
    mov byte [ebx + 0x16], 0
    mov byte [ebx + 0x17], 0
    mov word [ebx + 0x26], 0
    mov word [ebx + 0x28], 0
    mov word [ebx + 0x2a], 0
    mov byte [ebx + 0x11], 0
    dec dword [0xaba4]
    call 0x592f0
    mov eax, dword [0x216f7c]
    mov dword [0xab20], eax
loc_59b38:
    lea esp, [ebp - 0x10]
    pop edi
    pop esi
    pop ecx
    pop ebx
    pop ebp
    ret
    lea eax, [byte eax + 0]

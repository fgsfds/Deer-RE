bits 32
org 0x5853e

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define ROTATE_SPRITE 0x47f83
%define HITSCAN 0x414ef
%define INSERT_SPRITE 0x40d50
%define CHANGE_SPRITE_SECT 0x410f9

    db 0x8b, 0xc0            ; mov eax, eax alignment

target_hit_dispatch:
    dd loc_5869c - 0x10000
    dd loc_5869f - 0x10000
    dd loc_586a4 - 0x10000
    dd loc_586a9 - 0x10000
    dd loc_586ae - 0x10000
    dd loc_586de - 0x10000
    dd loc_586e1 - 0x10000
    dd loc_586f0 - 0x10000
    dd loc_586e6 - 0x10000
    dd loc_586ed - 0x10000

hit_target:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    mov esi, eax
    movsx ebx, ax
    mov edx, 0x4e9c
    mov eax, ebx
    call 0x513b8
    mov eax, dword [0xcf65c]
    mov edx, 0x4eac
    sar eax, 0x10
    call 0x51408
    cmp dword [0xaafc], 0
    jne near loc_58781
    lea ecx, [ebx*4]
    sub ecx, ebx
    shl ecx, 2
    sub ecx, ebx
    shl ecx, 2
    mov dx, word [ecx + 0x191376]
    cmp dx, 0x434
    jne short loc_585d6
    mov ecx, dword [0xab00]
    inc ecx
    mov eax, 1
    mov dword [0xab00], ecx
    jmp near loc_58772
loc_585d6:
    cmp word [ecx + 0x191382], 0x328
    jne near loc_58781
    mov ecx, edx
    cmp dx, 0x1bc7
    jb short loc_585fc
    jbe short loc_58607
    cmp dx, 0x1bc8
    je short loc_5860e
    jmp near loc_58781
loc_585fc:
    cmp dx, 0x1bc6
    jne near loc_58781
loc_58607:
    mov ecx, 1
    jmp short loc_58613
loc_5860e:
    mov ecx, 4
loc_58613:
    movsx edx, si
    lea edi, [edx*4]
    sub edi, edx
    shl edi, 2
    sub edi, edx
    shl edi, 2
    xor ebx, ebx
    mov eax, dword [edi + 0x191374]
    xor edx, edx
    sar eax, 0x10
    call 0x58c00
    mov ax, word [edi + 0x191388]
    cwde
    test eax, eax
    jns short loc_58647
    neg eax
loc_58647:
    mov edx, eax
    sar edx, 0x1f
    shl edx, 5
    db 0x1b, 0xc2    ; Watcom encoding of sbb eax, edx
    sar eax, 5
    add ecx, eax
    mov eax, dword [edi + 0x19137e]
    mov edx, 0x4ebc
    sar eax, 0x10
    call 0x514c0
    mov edx, dword [edi + 0x19137e]
    sar edx, 0x10
    lea eax, [edx*4]
    add eax, edx
    mov ax, word [nosplit eax*8 + 0x20a08c]
    db 0x81, 0xe8
    dd 0x7d4    ; Watcom encoding of sub eax, 0x7d4
    cmp ax, strict word 4
    ja short loc_586b3
    and eax, strict dword 0xffff
    jmp dword [cs:nosplit eax*4 + target_hit_dispatch - 0x10000]
loc_5869c:
    inc ecx
    jmp short loc_586bd
loc_5869f:
    add ecx, 2
    jmp short loc_586bd
loc_586a4:
    add ecx, 4
    jmp short loc_586bd
loc_586a9:
    add ecx, 8
    jmp short loc_586bd
loc_586ae:
    add ecx, 0x10
    jmp short loc_586bd
loc_586b3:
    mov eax, 0x4ecc
    call PRINT_NOTICE
loc_586bd:
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov eax, dword [eax + 0x8c42f]
    cmp eax, 4
    ja short loc_586f0
    jmp dword [cs:nosplit eax*4 + 0x48554]
loc_586de:
    inc ecx
    jmp short loc_586f0
loc_586e1:
    add ecx, 2
    jmp short loc_586f0
loc_586e6:
    mov ecx, 2
    jmp short loc_586f0
loc_586ed:
    add ecx, 3
loc_586f0:
    movsx edi, si
    lea ebx, [edi*4]
    sub ebx, edi
    shl ebx, 2
    sub ebx, edi
    shl ebx, 2
    mov ah, byte [ebx + 0x191375]
    or ah, 0x80
    mov dl, ah
    mov byte [ebx + 0x191375], ah
    and dl, 0xfe
    mov byte [ebx + 0x191375], dl
    mov edx, dword [0xcf65c]
    sar edx, 0x10
    imul edx, edx, strict dword 0x623
    mov edx, dword [edx + 0x8c106]
    mov eax, 0x57
    sar edx, 0x10
    call 0x51c68
    mov eax, edi
    mov esi, 1
    call 0x584a4
    mov word [ebx + 0x191392], si
    cmp ecx, 0x12
    jbe short loc_58762
    mov eax, 0x200
    call 0x5a250
loc_58762:
    mov ebx, dword [0xab00]
    add ebx, ecx
    mov eax, ecx
    mov dword [0xab00], ebx
loc_58772:
    call 0x58a30
    mov eax, dword [0xab00]
    call 0x53848
loc_58781:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    times 5 db 0    ; Alignment

move_arrows:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x18
    mov esi, dword [0x2175dc]
    sar esi, 0x10
    test esi, esi
    jl near loc_588c5
loc_587ac:
    mov eax, dword [nosplit esi*2 + 0x18cf66]
    sar eax, 0x10
    mov dword [ebp - 0x2c], eax
    movsx eax, si
    imul edi, esi, 0x2c
    mov edx, 0x4ef4
    add edi, strict dword 0x191368
    mov dword [ebp - 0x1c], eax
    call 0x513b8
    mov dx, word [edi + 0x18]
    test dx, dx
    jl near loc_588b3
    cmp dx, word [0x217fce]
    jge near loc_588b3
    mov eax, dword [ebp - 0x1c]
    call 0x1a0b8
    push dword 0x1000040
    mov eax, dword [edi]
    mov ecx, dword [edi + 0x22]
    mov ebx, dword [edi + 0x20]
    mov edx, dword [edi + 0x1e]
    mov dword [ebp - 0x24], eax
    mov eax, dword [edi + 4]
    sar ecx, 0x10
    mov dword [ebp - 0x28], eax
    mov eax, dword [edi + 8]
    sar ebx, 0x10
    mov dword [ebp - 0x20], eax
    mov ax, word [edi + 0x18]
    sar edx, 0x10
    mov word [ebp - 0x18], ax
    mov eax, dword [ebp - 0x1c]
    call 0x24024
    mov ebx, eax
    test ax, ax
    je near loc_588ba
    mov eax, dword [ebp - 0x24]
    mov dword [edi], eax
    mov eax, dword [ebp - 0x28]
    mov edx, dword [ebp - 0x1a]
    mov dword [edi + 4], eax
    mov eax, dword [ebp - 0x20]
    sar edx, 0x10
    mov dword [edi + 8], eax
    mov eax, esi
    call CHANGE_SPRITE_SECT
    movsx eax, bx
    and eax, strict dword 0xc000
    cmp eax, strict dword 0xc000
    jne short loc_5888d
    mov eax, 0x3b
    mov edx, esi
    and bh, 0xf
    call 0x51c68
    call 0x56ad8
    movsx ebx, bx
    mov edx, eax
    mov eax, ebx
    call 0x53854
    mov eax, ebx
    call 0x58568
    jmp short loc_588b3
loc_5888d:
    cmp eax, strict dword 0x8000
    jne short loc_588a9
    cmp dword [0xbffeb], 3
    jle short loc_588a9
    mov eax, 0x3b
    mov edx, esi
    call 0x51c68
loc_588a9:
    mov eax, 4
    call 0x5a250
loc_588b3:
    mov eax, esi
    call 0x40ecd
loc_588ba:
    mov esi, dword [ebp - 0x2c]
    test esi, esi
    jge near loc_587ac
loc_588c5:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    nop

spawn_arrow:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    movsx ebx, ax
    mov eax, ebx
    imul ebx, ebx, strict dword 0x623
    mov edx, 0x4f04
    call 0x51408
    add ebx, strict dword 0x8be10
    mov edx, 0x4f1c
    mov eax, ebx
    call 0x5144c
    mov eax, dword [ebx + 0x298]
    mov edx, 0x329
    sar eax, 0x10
    call INSERT_SPRITE
    test ax, ax
    jl short loc_5891c
    cmp ax, strict word 0x1000
    jl short loc_5892b
loc_5891c:
    mov eax, 0x4f34
    call PRINT_NOTICE
    jmp near loc_58a26
loc_5892b:
    movsx edx, ax
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    shl eax, 2
    add eax, strict dword 0x191368
    jne short loc_58959
    mov eax, 0x4f5c
    call PRINT_NOTICE
    lea esp, [ebp - 0x10]
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_58959:
    mov edx, dword [ebx + 0x214]
    mov dword [eax], edx
    mov edx, dword [ebx + 0x218]
    mov dword [eax + 4], edx
    mov edx, dword [ebx + 0x21c]
    mov dword [eax + 8], edx
    mov dx, word [ebx + 0x294]
    add edx, 3
    and dh, 7
    mov word [eax + 0x1c], dx
    mov edx, dword [eax + 0x1a]
    sar edx, 0x10
    add edx, strict dword 0x200
    and edx, strict dword 0x7ff
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    sar edx, 0x10
    sar edx, 2
    mov word [eax + 0x20], dx
    mov dx, word [eax + 0x1c]
    and dh, 7
    movsx edx, dx
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    sar edx, 0x10
    sar edx, 2
    mov word [eax + 0x22], dx
    mov cx, word [ebx + 0x220]
    mov word [eax + 0xe], 0xd7a
    mov word [eax + 0xc], 1
    mov word [eax + 0x1e], 0
    mov byte [eax + 0x12], 4
    mov byte [eax + 0x14], 0xe
    mov byte [eax + 0x15], 0xe
    mov byte [eax + 0x10], 0
    mov byte [eax + 0x16], 0
    mov byte [eax + 0x17], 0
    mov word [eax + 0x26], 0
    mov word [eax + 0x28], 0
    mov edx, 0x64
    mov word [eax + 0x2a], 0
    sub edx, ecx
    mov byte [eax + 0x11], 0
    inc edx
    mov si, word [eax + 0xc]
    shl edx, 9
    or esi, strict dword 0x8001
    mov word [eax + 0x24], dx
    mov word [eax + 0xc], si
loc_58a26:
    lea esp, [ebp - 0x10]
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    times 1 db 0    ; Alignment

add_range_score:
    push ebp
    mov ebp, esp
    push edx
    mov edx, dword [0xab0c]
    add edx, eax
    cmp edx, strict dword 0x1869f
    jbe short loc_58a46
    xor edx, edx
loc_58a46:
    mov dword [0xab08], 0x80
    mov dword [0xab0c], edx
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
    sub esp, 0xc
    mov ebx, eax
    mov ecx, 0xa
    xor edx, edx
    div ecx
    mov esi, 0x64
    mov ecx, edx
    mov eax, ebx
    xor edx, edx
    div esi
    mov esi, 0xa
    mov eax, edx
    xor edx, edx
    div esi
    mov esi, 0x3e8
    mov dword [ebp - 0x20], eax
    xor edx, edx
    mov eax, ebx
    div esi
    mov esi, 0x64
    mov eax, edx
    xor edx, edx
    div esi
    mov edi, 0x2710
    mov esi, eax
    xor edx, edx
    mov eax, ebx
    div edi
    mov edi, 0x3e8
    mov eax, edx
    xor edx, edx
    div edi
    mov edx, 0x186a0
    mov edi, eax
    mov dword [ebp - 0x18], edx
    mov eax, ebx
    mov ebx, dword [ebp - 0x18]
    xor edx, edx
    div ebx
    mov ebx, 0x2710
    mov eax, edx
    xor edx, edx
    div ebx
    mov dword [ebp - 0x1c], eax
    mov eax, dword [0x216f84]
    push eax
    mov edx, dword [0x216f88]
    push edx
    push byte 0
    push byte 0
    push dword 0xca
    push byte 0
    add ecx, strict dword 0x679
    push byte 0
    mov ebx, 0x5800
    mov eax, 0xf30000
    push ecx
    mov edx, 0xb90000
    xor ecx, ecx
    call ROTATE_SPRITE
    mov ebx, dword [0x216f84]
    push ebx
    mov ecx, dword [0x216f88]
    push ecx
    push byte 0
    push byte 0
    push dword 0xca
    push byte 0
    mov eax, dword [ebp - 0x20]
    mov edx, 0xb90000
    push byte 0
    add eax, strict dword 0x679
    mov ebx, 0x5800
    push eax
    xor ecx, ecx
    mov eax, 0xeb0000
    call ROTATE_SPRITE
    mov eax, dword [0x216f84]
    push eax
    mov edx, dword [0x216f88]
    push edx
    push byte 0
    push byte 0
    push dword 0xca
    push byte 0
    add esi, strict dword 0x679
    push byte 0
    mov ebx, 0x5800
    xor ecx, ecx
    push esi
    mov eax, 0xe30000
    mov edx, 0xb90000
    call ROTATE_SPRITE
    mov ebx, dword [0x216f84]
    push ebx
    mov ecx, dword [0x216f88]
    push ecx
    push byte 0
    push byte 0
    push dword 0xca
    push byte 0
    add edi, strict dword 0x679
    push byte 0
    mov edx, 0xb90000
    mov eax, 0xdb0000
    push edi
    mov ebx, 0x5800
    xor ecx, ecx
    call ROTATE_SPRITE
    mov esi, dword [0x216f84]
    push esi
    mov edi, dword [0x216f88]
    push edi
    push byte 0
    push byte 0
    push dword 0xca
    push byte 0
    mov eax, dword [ebp - 0x1c]
    mov ebx, 0x5800
    push byte 0
    add eax, strict dword 0x679
    mov edx, 0xb90000
    push eax
    xor ecx, ecx
    mov eax, 0xd30000
    call ROTATE_SPRITE
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

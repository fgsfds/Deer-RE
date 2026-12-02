bits 32
org 0x5534b

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define ROTATE_SPRITE 0x47f83
%define HITSCAN 0x414ef
%define INSERT_SPRITE 0x40d50
%define CHANGE_SPRITE_SECT 0x410f9

    nop

dispatch_5534c:
    dd loc_556e9 - 0x10000
    dd loc_556a3 - 0x10000
    dd loc_5565a - 0x10000
    dd loc_55613 - 0x10000
    dd loc_555cc - 0x10000
    dd loc_55586 - 0x10000
    dd loc_55540 - 0x10000
    dd loc_554fa - 0x10000
    dd loc_554b4 - 0x10000

shotgun_fire:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x38
    mov edx, eax
    xor ebx, ebx
    mov word [ebp - 0x20], bx
    mov word [ebp - 0x1c], bx
    mov word [ebp - 0x18], bx
    xor ebx, ebx
    mov edi, dword [0xa3c0]
    mov dword [ebp - 0x44], ebx
    mov dword [ebp - 0x48], ebx
    mov dword [ebp - 0x4c], ebx
    test edi, edi
    jne short loc_553b3
    cmp dword [0xa3bc], 5
    jne short loc_553b3
    mov eax, 0x10
    call 0x5a250
loc_553b3:
    cmp dword [0xa3bc], 5
    jne near loc_558c6
    cmp dword [0xa3c0], 0
    je near loc_558c6
    mov eax, 6
    call 0x55284
    cmp eax, 6
    jne near loc_558c6
    movsx ebx, dx
    mov eax, ebx
    imul ebx, ebx, strict dword 0x623
    mov edx, 0x4678
    mov edi, 9
    call 0x51408
    add ebx, strict dword 0x8be10
    mov edx, 0x4688
    mov eax, ebx
    mov dword [ebp - 0x34], edi
    call 0x5144c
    mov edx, dword [ebx + 0x2f6]
    mov eax, 4
    sar edx, 0x10
    mov esi, ebx
    call 0x51c68
loc_55424:
    mov eax, dword [esi + 0x214]
    mov dword [ebp - 0x28], eax
    mov eax, dword [esi + 0x218]
    mov edx, dword [esi + 0x244]
    mov dword [ebp - 0x40], eax
    mov eax, dword [esi + 0x21c]
    add eax, edx
    mov ebx, dword [0xa3c8]
    mov dword [ebp - 0x2c], eax
    cmp ebx, 7
    jne short loc_55473
    mov eax, 2
    mov ebx, 4
    mov edx, 8
    mov edi, 0x1000
    mov dword [ebp - 0x24], edx
    mov dword [ebp - 0x38], edi
    mov edx, 0x800
    jmp short loc_5548f
loc_55473:
    mov eax, 2
    mov edi, 4
    mov edx, 0x200
    mov ecx, 0x400
    mov ebx, eax
    mov dword [ebp - 0x24], edi
    mov dword [ebp - 0x38], ecx
loc_5548f:
    mov edi, 0x64
    sub edi, dword [esi + 0x220]
    mov ecx, dword [ebp - 0x34]
    dec ecx
    shl edi, 0xb
    cmp ecx, 8
    ja near loc_558c6
    shl ecx, 2
    jmp dword [cs:ecx + dispatch_5534c - 0x10000]
loc_554b4:
    add ax, word [esi + 0x294]
    sub eax, ebx
    and ah, 7
    movsx ebx, ax
    add ebx, strict dword 0x200
    and ah, 7
    and ebx, strict dword 0x7ff
    cwde
    add edi, edx
    mov ebx, dword [nosplit ebx*2 + 0x1bd566]
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    sar ebx, 0x10
    sar eax, 0x10
    mov dword [ebp - 0x3c], ebx
    mov dword [ebp - 0x30], eax
    xor edx, edx
    xor ebx, ebx
    xor eax, eax
    jmp near loc_55746
loc_554fa:
    add ax, word [esi + 0x294]
    add eax, ebx
    and ah, 7
    movsx ebx, ax
    add ebx, strict dword 0x200
    and ah, 7
    and ebx, strict dword 0x7ff
    cwde
    add edi, edx
    mov ebx, dword [nosplit ebx*2 + 0x1bd566]
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    sar ebx, 0x10
    sar eax, 0x10
    mov dword [ebp - 0x3c], ebx
    mov dword [ebp - 0x30], eax
    xor edx, edx
    xor ebx, ebx
    xor eax, eax
    jmp near loc_55746
loc_55540:
    add ax, word [esi + 0x294]
    sub eax, ebx
    and ah, 7
    movsx ebx, ax
    add ebx, strict dword 0x200
    and ah, 7
    and ebx, strict dword 0x7ff
    cwde
    sub edi, edx
    mov ebx, dword [nosplit ebx*2 + 0x1bd566]
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    sar ebx, 0x10
    sar eax, 0x10
    mov dword [ebp - 0x3c], ebx
    mov dword [ebp - 0x30], eax
    xor edx, edx
    xor ebx, ebx
    xor eax, eax
    jmp near loc_55746
loc_55586:
    add ax, word [esi + 0x294]
    add eax, ebx
    and ah, 7
    movsx ebx, ax
    add ebx, strict dword 0x200
    and ah, 7
    and ebx, strict dword 0x7ff
    cwde
    sub edi, edx
    mov ebx, dword [nosplit ebx*2 + 0x1bd566]
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    sar ebx, 0x10
    sar eax, 0x10
    mov dword [ebp - 0x3c], ebx
    mov dword [ebp - 0x30], eax
    xor edx, edx
    xor ebx, ebx
    xor eax, eax
    jmp near loc_55746
loc_555cc:
    add ax, word [esi + 0x294]
    and ah, 7
    movsx edx, ax
    and ah, 7
    add edx, strict dword 0x200
    cwde
    and edx, strict dword 0x7ff
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    sar eax, 0x10
    sar edx, 0x10
    mov dword [ebp - 0x30], eax
    mov eax, dword [ebp - 0x38]
    mov dword [ebp - 0x3c], edx
    sub edi, eax
    xor edx, edx
    xor ebx, ebx
    xor eax, eax
    jmp near loc_55746
loc_55613:
    add ax, word [esi + 0x294]
    and ah, 7
    movsx edx, ax
    add edx, strict dword 0x200
    and ah, 7
    and edx, strict dword 0x7ff
    cwde
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    sar edx, 0x10
    sar eax, 0x10
    mov dword [ebp - 0x3c], edx
    mov edx, dword [ebp - 0x38]
    mov dword [ebp - 0x30], eax
    add edi, edx
    xor edx, edx
    xor ebx, ebx
    xor eax, eax
    jmp near loc_55746
loc_5565a:
    mov cx, word [esi + 0x294]
    mov edx, dword [ebp - 0x24]
    add eax, ecx
    sub eax, edx
    and ah, 7
    movsx edx, ax
    add edx, strict dword 0x200
    and ah, 7
    and edx, strict dword 0x7ff
    cwde
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    sar edx, 0x10
    sar eax, 0x10
    mov dword [ebp - 0x3c], edx
    mov dword [ebp - 0x30], eax
    xor edx, edx
    xor ebx, ebx
    xor eax, eax
    jmp near loc_55746
loc_556a3:
    mov bx, word [esi + 0x294]
    mov ecx, dword [ebp - 0x24]
    add eax, ebx
    add eax, ecx
    and ah, 7
    movsx edx, ax
    add edx, strict dword 0x200
    and ah, 7
    and edx, strict dword 0x7ff
    cwde
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    sar edx, 0x10
    sar eax, 0x10
    mov dword [ebp - 0x3c], edx
    mov dword [ebp - 0x30], eax
    xor edx, edx
    xor ebx, ebx
    xor eax, eax
    jmp short loc_55746
loc_556e9:
    add ax, word [esi + 0x294]
    and ah, 7
    movsx edx, ax
    add edx, strict dword 0x200
    and ah, 7
    and edx, strict dword 0x7ff
    cwde
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    sar edx, 0x10
    sar eax, 0x10
    mov dword [ebp - 0x3c], edx
    mov dword [ebp - 0x30], eax
    xor edx, edx
    xor ebx, ebx
    xor eax, eax
    jmp short loc_55746
loc_55728:
    add ebx, 4
    mov ecx, dword [eax + 0x20a06c]
    add eax, 0x28
    mov dword [ebx + 0x21b28c], ecx
    mov ecx, 0xfff9c000
    inc edx
    mov dword [eax + 0x20a044], ecx
loc_55746:
    mov ecx, dword [0x217fcc]
    sar ecx, 0x10
    cmp edx, ecx
    jl short loc_55728
    push dword 0x1000040
    lea eax, [ebp - 0x4c]
    push eax
    lea eax, [ebp - 0x48]
    push eax
    lea eax, [ebp - 0x44]
    push eax
    lea eax, [ebp - 0x1c]
    push eax
    lea eax, [ebp - 0x18]
    push eax
    lea eax, [ebp - 0x20]
    push eax
    push edi
    mov ebx, dword [ebp - 0x30]
    mov ecx, dword [ebp - 0x3c]
    push ebx
    mov edx, dword [ebp - 0x40]
    mov eax, dword [ebp - 0x28]
    push ecx
    mov ecx, dword [esi + 0x298]
    mov ebx, dword [ebp - 0x2c]
    sar ecx, 0x10
    call HITSCAN
    xor ebx, ebx
    xor eax, eax
    xor edx, edx
    jmp short loc_557ab
loc_55798:
    add eax, 0x28
    mov ecx, dword [edx + 0x21b290]
    add edx, 4
    inc ebx
    mov dword [eax + 0x20a044], ecx
loc_557ab:
    mov ecx, dword [0x217fcc]
    sar ecx, 0x10
    cmp ebx, ecx
    jl short loc_55798
    mov edi, dword [ebp - 0x34]
    dec edi
    mov ebx, dword [ebp - 0x20]
    mov dword [ebp - 0x34], edi
    test bx, bx
    jge short loc_557d6
    mov eax, 0x4698
    call PRINT_NOTICE
    jmp near loc_558c6
loc_557d6:
    mov eax, dword [ebp - 0x4c]
    mov edx, dword [ebp - 0x48]
    mov ebx, dword [ebp - 0x22]
    mov ecx, dword [ebp - 0x44]
    push eax
    sar ebx, 0x10
    mov eax, dword [ebp - 0x1a]
    push edx
    mov edx, dword [ebp - 0x1e]
    sar eax, 0x10
    sar edx, 0x10
    call 0x51678
    cmp word [ebp - 0x1c], 0
    jl near loc_558b2
    mov eax, dword [ebp - 0x1e]
    mov edx, 0x46bc
    sar eax, 0x10
    call 0x513b8
    mov eax, dword [ebp - 0x1e]
    sar eax, 0x10
    imul eax, eax, 0x2c
    mov edx, dword [eax + 0x191372]
    sar edx, 0x10
    cmp edx, strict dword 0x8000
    jne short loc_55841
    mov eax, 0x46cc
    call PRINT_NOTICE
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_55841:
    mov eax, dword [eax + 0x19137e]
    mov edx, 0x46ec
    sar eax, 0x10
    call 0x514c0
    mov eax, dword [ebp - 0x1e]
    sar eax, 0x10
    imul edx, eax, 0x2c
    mov edx, dword [edx + 0x19137e]
    sar edx, 0x10
    imul edx, edx, 0x28
    cmp word [edx + 0x20a08c], 0x7d0
    jne short loc_55888
    mov eax, 0x46fc
    call PRINT_NOTICE
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_55888:
    mov edx, dword [0xa3c8]
    call 0x53854
    mov eax, dword [ebp - 0x1e]
    sar eax, 0x10
    call 0x58568
    cmp dword [ebp - 0x34], 0
    jg near loc_55424
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_558b2:
    mov eax, 4
    call 0x5a250
    cmp dword [ebp - 0x34], 0
    jg near loc_55424
loc_558c6:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

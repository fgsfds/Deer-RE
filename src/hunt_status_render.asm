bits 32
org 0x58fd8

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define ROTATE_SPRITE 0x47f83
%define HITSCAN 0x414ef
%define INSERT_SPRITE 0x40d50
%define CHANGE_SPRITE_SECT 0x410f9


status_dispatch:
    dd loc_59027 - 0x10000
    dd loc_5902e - 0x10000
    dd loc_5902e - 0x10000
    dd loc_59035 - 0x10000
    dd loc_5903c - 0x10000
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    mov eax, dword [0xcf65c]
    mov edx, 0x4fd8
    sar eax, 0x10
    call 0x51408
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov eax, dword [eax + 0x8c42f]
    xor ebx, ebx
    cmp eax, 4
    ja short loc_59043
    jmp dword [cs:nosplit eax*4 + status_dispatch - 0x10000]
loc_59027:
    call 0x56718
    jmp short loc_59041
loc_5902e:
    call 0x55fc0
    jmp short loc_59041
loc_59035:
    call 0x55928
    jmp short loc_59041
loc_5903c:
    call 0x56ad8
loc_59041:
    mov ebx, eax
loc_59043:
    mov edx, dword [0x216f84]
    push edx
    mov ecx, dword [0x216f88]
    push ecx
    push byte 0
    push byte 0
    push dword 0x8a
    push byte 0
    mov eax, 0x610000
    push byte 0
    add ebx, strict dword 0x6af
    mov edx, 0xbb0000
    push ebx
    xor ecx, ecx
    mov ebx, 0x8000
    call ROTATE_SPRITE
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    nop

render_status_bar:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 4
    mov eax, dword [0xcf65c]
    mov edx, 0x4ff4
    sar eax, 0x10
    call 0x51408
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    test byte [eax + 0x8c34c], 4
    je short loc_590c8
    call 0x267b0
    cmp eax, strict dword 0x12c
    je near loc_592e6
loc_590c8:
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, dword [eax + 0x8c0a2]
    mov eax, dword [0xbf560]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov eax, dword [eax + 0x8c0a4]
    sar edx, 0x10
    sar eax, 0x10
    sub edx, eax
    mov eax, edx
    test eax, eax
    jns short loc_59100
    neg eax
loc_59100:
    cmp eax, 0x10
    jle short loc_5910f
    mov dword [0xab08], 2
loc_5910f:
    call 0x5743c
    mov edx, eax
    mov word [ebp - 0x18], ax
    call 0x50fe0
    and eax, strict dword 0x3ff
    cmp eax, 0x40
    jge short loc_59146
    sub eax, 0x20
    add edx, eax
    mov word [ebp - 0x18], dx
    mov dh, byte [ebp - 0x17]
    mov ebx, 4
    and dh, 7
    mov dword [0xab08], ebx
    mov byte [ebp - 0x17], dh
loc_59146:
    cmp dword [0xab08], 0
    je near loc_592e6
    mov edx, dword [0xab1c]
    lea eax, [edx + 1]
    mov dword [0xab1c], eax
    mov eax, 3
    call 0x51028
    cmp dword [0xbffeb], 4
    jge short loc_591a4
    mov edx, dword [0x216f84]
    push edx
    mov ebx, dword [0x216f88]
    push ebx
    push byte 0
    push byte 0
    push dword 0xda
    push byte 0
    push byte 4
    xor ecx, ecx
    xor eax, eax
    push dword 0x66f
    mov edx, 0xa60000
    mov ebx, 0x8000
    jmp short loc_591d1
loc_591a4:
    mov edi, dword [0x216f84]
    push edi
    mov eax, dword [0x216f88]
    push eax
    push byte 0
    push byte 0
    push dword 0xda
    push byte 0
    push byte 4
    mov ebx, 0x8000
    mov edx, 0xa60000
    push dword 0x6ae
    xor ecx, ecx
    xor eax, eax
loc_591d1:
    call ROTATE_SPRITE
    call 0x58d14
    mov ecx, dword [0xbffeb]
    test ecx, ecx
    jle short loc_5921f
    cmp ecx, 4
    jge short loc_5921f
    mov edi, dword [0x216f84]
    push edi
    mov eax, dword [0x216f88]
    push eax
    push byte 0
    push byte 0
    push dword 0xda
    push byte 0
    push byte 4
    mov ebx, 0x8000
    mov edx, 0xa60000
    push dword 0x6bd
    xor ecx, ecx
    mov eax, 0xd80000
    call ROTATE_SPRITE
loc_5921f:
    call 0x58fec
    mov edx, dword [0x216f84]
    push edx
    mov ebx, dword [0x216f88]
    push ebx
    push byte 0
    push byte 0
    push dword 0x8a
    push byte 0
    mov ecx, dword [ebp - 0x1a]
    mov eax, 0x9b0000
    push byte 0
    sar ecx, 0x10
    push dword 0x665
    mov edx, 0xb90000
    mov ebx, 0x8000
    call ROTATE_SPRITE
    cmp dword [0xbffeb], 4
    jge short loc_592b3
    mov ecx, dword [0xbf560]
    sar ecx, 0x10
    imul ecx, ecx, strict dword 0x623
    mov esi, dword [0x216f84]
    push esi
    mov edi, dword [0x216f88]
    push edi
    push byte 0
    push byte 0
    push dword 0x8a
    push byte 0
    mov ebx, 0x8000
    mov edx, 0xb70000
    push byte 0
    mov eax, 0x12d0000
    mov ecx, dword [ecx + 0x8c0a2]
    push dword 0x666
    sar ecx, 0x10
    call ROTATE_SPRITE
loc_592b3:
    cmp dword [0xbffeb], 3
    jle short loc_592c1
    call 0x580c8
loc_592c1:
    mov eax, dword [0xbffeb]
    call 0x58f40
    cmp dword [0xbffeb], 3
    jle short loc_592de
    mov eax, dword [0xab0c]
    call 0x58a5c
loc_592de:
    xor ebx, ebx
    mov dword [0xab08], ebx
loc_592e6:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

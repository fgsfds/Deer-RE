bits 32
org 0x526a4

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4
%define sound_variant_dispatch 0x52694

animal_call_sound:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    mov ebx, eax
    movsx ecx, dx
    mov eax, ecx
    imul ecx, ecx, strict dword 0x623
    mov edx, 0x4198
    call 0x51408
    mov eax, 0x8be10
    mov edx, 0x41b4
    add eax, ecx
    movsx ebx, bx
    call 0x5144c
    mov edx, 0x41d0
    mov eax, ebx
    call 0x513b8
    lea eax, [ebx*4]
    sub eax, ebx
    shl eax, 2
    sub eax, ebx
    shl eax, 2
    mov edx, 0x41ec
    add eax, strict dword 0x191368
    call 0x513e4
    mov eax, ebx
    call 0x51588
    test eax, eax
    je near loc_52790
    mov eax, dword [0xbffeb]
    cmp eax, 3
    ja near loc_52790
    jmp dword [cs:nosplit eax*4 + sound_variant_dispatch - 0x10000]
loc_52725:
    cmp dword [0xbda6d], 0
    jne short loc_52790
    mov ax, word [ecx + 0x8c108]
    movsx edx, ax
    mov eax, 0xc
    jmp short loc_5278b
loc_5273f:
    cmp dword [0xbdaa1], 0
    jne short loc_52790
    mov ax, word [ecx + 0x8c108]
    movsx edx, ax
    mov eax, 0x10
    jmp short loc_5278b
loc_52759:
    cmp dword [0xbdad5], 0
    jne short loc_52790
    mov ax, word [ecx + 0x8c108]
    movsx edx, ax
    mov eax, 0x14
    jmp short loc_5278b
loc_52773:
    cmp dword [0xbdb09], 0
    jne short loc_52790
    mov ax, word [ecx + 0x8c108]
    movsx edx, ax
    mov eax, 0x18
loc_5278b:
    call 0x2c0ac
loc_52790:
    lea esp, [ebp - 8]
    pop ecx
    pop ebx
    pop ebp
    ret

bits 32
org 0x581ea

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
    sub esp, 0x18
    xor edx, edx
    mov edi, dword [0x2175da]
    mov dword [ebp - 0x2c], edx
    mov dword [ebp - 0x28], edx
    mov dword [ebp - 0x24], edx
    xor edx, edx
    sar edi, 0x10
    mov word [ebp - 0x18], dx
    test edi, edi
    jl near loc_5834c
loc_58219:
    mov eax, dword [nosplit edi*2 + 0x18cf66]
    sar eax, 0x10
    mov dword [ebp - 0x1c], eax
    movsx eax, di
    imul esi, edi, 0x2c
    mov edx, 0x4e70
    mov dword [ebp - 0x20], eax
    call 0x513b8
    mov eax, dword [0xaafc]
    add esi, strict dword 0x191368
    test eax, eax
    je short loc_5824c
    xor eax, eax
    jmp short loc_5828b
loc_5824c:
    mov eax, dword [esi]
    mov dword [ebp - 0x2c], eax
    mov eax, dword [esi + 4]
    mov dword [ebp - 0x28], eax
    mov eax, dword [esi + 8]
    mov dword [ebp - 0x24], eax
    mov ax, word [esi + 0x18]
    mov edx, dword [0x1be166]
    mov word [ebp - 0x18], ax
    mov eax, dword [esi + 0x1e]
    sar edx, 0x10
    sar eax, 0x10
    imul edx, eax
    push dword 0x1000040
    xor ecx, ecx
    xor ebx, ebx
    mov eax, dword [ebp - 0x20]
    sar edx, 0xe
    call 0x24024
loc_5828b:
    test ax, ax
    jne short loc_5829d
    mov ebx, dword [ebp - 0x18]
    cmp bx, word [esi + 0x18]
    je near loc_58341
loc_5829d:
    mov eax, dword [ebp - 0x2c]
    mov dword [esi], eax
    mov eax, dword [ebp - 0x28]
    mov edx, dword [ebp - 0x1a]
    mov dword [esi + 4], eax
    mov eax, dword [ebp - 0x24]
    sar edx, 0x10
    mov dword [esi + 8], eax
    mov eax, edi
    call CHANGE_SPRITE_SECT
    neg word [esi + 0x22]
    call 0x50fe0
    mov edx, eax
    mov ebx, 0xe0
    sar edx, 0x1f
    idiv ebx
    mov ebx, edx
    add ebx, 0x40
    mov word [esi + 0x20], bx
    mov eax, dword [esi + 0x20]
    sar eax, 0x10
    cmp eax, -1
    jne short loc_582ec
    mov eax, ebx
    neg eax
    mov word [esi + 0x20], ax
loc_582ec:
    xor byte [esi + 0xc], 4
    movsx eax, di
    call 0x584a4
    cmp word [esi + 0x2a], 0
    je short loc_58341
    mov dl, byte [esi + 0xd]
    or dl, 1
    mov byte [esi + 0xd], dl
    mov dh, dl
    mov word [esi + 0x2a], 0
    and dh, 0x7f
    mov byte [esi + 0xd], dh
    call 0x50fe0
    mov edx, eax
    mov ebx, 0xe0
    sar edx, 0x1f
    idiv ebx
    mov ebx, edx
    add ebx, 0x40
    mov word [esi + 0x20], bx
    mov eax, dword [esi + 0x20]
    sar eax, 0x10
    cmp eax, -1
    jne short loc_58341
    neg ebx
    mov word [esi + 0x20], bx
loc_58341:
    mov edi, dword [ebp - 0x1c]
    test edi, edi
    jge near loc_58219
loc_5834c:
    cmp dword [0xbffeb], 3
    jle short loc_5835a
    call 0x57fd4
loc_5835a:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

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

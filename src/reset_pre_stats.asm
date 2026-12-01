bits 32
org 0x2d284

%define PRINT_NOTICE 0x5130c
%define GAME_EXIT 0x14f28
%define SPAWN 0x15ee0
%define KRAND 0x46fa0
%define ROTATE_SPRITE 0x47f83
%define reset_weapons 0x2cfa4
%define reset_inventory 0x2d098

    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push esi
    push edi
    sub esp, 4
    mov cx, word [0x9370]
    mov esi, eax
    mov byte [ebp - 0x14], dl
    movsx edx, ax
    imul edx, edx, strict dword 0x623
    xor ebx, ebx
    mov word [0xbf56a], bx
    xor eax, eax
    add edx, strict dword 0x8be10
    test cx, cx
    jle short loc_2d2cf
    mov edi, 0xffffffff
loc_2d2be:
    movsx ebx, ax
    inc eax
    mov word [nosplit ebx*2 + 0x8b280], di
    cmp ax, cx
    jl short loc_2d2be
loc_2d2cf:
    mov byte [edx + 0x53f], 0
    mov word [edx + 0x304], 0
    mov dword [edx + 0x274], 0
    mov byte [edx + 0x571], 0
    mov byte [edx + 0x577], 0
    mov byte [edx + 0x576], 0
    mov word [edx + 0x57d], 0
    mov word [edx + 0x57b], 0
    mov byte [edx + 0x554], 0
    mov word [edx + 0x52a], 6
    mov word [edx + 0x2ec], 5
    mov word [edx + 0x2ca], 0xffff
    mov word [edx + 0x514], 0
    mov edi, 0x11
    mov word [edx + 0x51c], 0
    mov ebx, dword [0xbfb03]
    mov byte [edx + 0x558], 0
    mov ax, word [0xcf65e]
    mov dword [edx + 0x258], 0
    mov word [0x9370], cx
    mov word [edx + 0x2fa], 0xffff
    mov word [0xbf562], ax
    mov dword [0x216f68], edi
    mov dword [edx + 0x268], ebx
    xor eax, eax
    xor ebx, ebx
    xor edi, edi
    mov word [0xbf56e], ax
    mov word [0xbf56c], ax
    mov dword [0xbd760], ebx
    mov word [0xbfaf7], ax
    mov dword [0xc30a0], ebx
    mov eax, 0xffffffff
    mov ebx, 0xffffffff
    mov word [0xbfafb], ax
    mov word [0xbf560], bx
    xor ah, ah
    xor bl, bl
    mov byte [0xbf573], ah
    xor eax, eax
    mov byte [0xc0042], bl
    mov dword [0x93b8], eax
    mov dword [0x93bc], eax
    xor edi, eax
    xor eax, eax
    mov bh, byte [ebp - 0x14]
    mov word [0x93ca], ax
    mov word [0x93c6], ax
    mov word [0x93c8], ax
    xor eax, eax
    mov word [0x93c0], di
    mov dword [0x93b0], eax
    mov dword [0x93b4], eax
    test bh, 8
    jne short loc_2d41a
    cmp word [0xcf65c], 2
    jl short loc_2d42d
loc_2d41a:
    cmp dword [0xbfb4b], 1
    je short loc_2d440
    cmp word [0xcf65c], 1
    jle short loc_2d440
loc_2d42d:
    movsx ebx, si
    mov eax, ebx
    call reset_weapons
    mov eax, ebx
    call reset_inventory
    jmp short loc_2d462
loc_2d440:
    cmp word [edx + 0x2c8], 0xa
    jne short loc_2d462
    mov di, word [edx + 0x2a8]
    mov word [edx + 0x2c8], 4
    inc edi
    mov word [edx + 0x2a8], di
loc_2d462:
    mov word [edx + 0x310], 0
    mov word [edx + 0x312], 0
    mov dword [edx + 0x280], 0
    mov dword [edx + 0x286], 0x20000
    mov dword [edx + 0x28a], 0x20000
    mov cx, word [0x9370]
    mov word [edx + 0x28e], 0
    mov eax, dword [0xbffe3]
    mov dword [edx + 0x290], 0
    cmp eax, 1
    jle short loc_2d4ee
    cmp dword [0xbfb4b], 1
    je short loc_2d4ee
    mov word [edx + 0x580], 1
    mov word [edx + 0x582], 1
    mov word [edx + 0x584], 1
    mov word [edx + 0x586], 1
    mov word [edx + 0x588], 1
    jmp short loc_2d51b
loc_2d4ee:
    mov word [edx + 0x580], 0
    mov word [edx + 0x582], 0
    mov word [edx + 0x584], 0
    mov word [edx + 0x586], 0
    mov word [edx + 0x588], 0
loc_2d51b:
    mov dword [edx + 0x590], 0
    mov word [edx + 0x594], 0x66f
    mov word [edx + 0x596], 0x66f
    mov word [edx + 0x598], 0
    mov word [edx + 0x59a], 0
    mov dword [edx + 0x59c], 0
    mov dword [edx + 0x5a0], 0
    mov byte [edx + 0x5a4], 1
    mov byte [edx + 0x5a5], 1
    mov byte [edx + 0x5a6], 0
    mov byte [edx + 0x5a7], 0
    mov byte [edx + 0x5a8], 0
    mov word [edx + 0x58a], 0
    mov dword [edx + 0x58c], 0
    mov word [edx + 0x5a9], 0
    mov ax, word [0xcf65c]
    mov word [edx + 0x5ab], 0
    cmp ax, strict word 2
    jge short loc_2d5e8
    mov ax, word [0xbffd7]
    shl eax, 2
    inc eax
    mov word [0xbf540], ax
    cmp ax, strict word 0x20
    jle short loc_2d5d0
    mov word [0xbf540], 0x20
loc_2d5d0:
    mov ax, word [0xbffd7]
    xor edx, edx
    inc eax
    mov word [0xbf542], dx
    mov word [0xbf546], ax
    jmp short loc_2d609
loc_2d5e8:
    mov edx, 0x20
    mov esi, 2
    xor ebx, ebx
    mov word [0xbf540], dx
    mov word [0xbf542], bx
    mov word [0xbf546], si
loc_2d609:
    mov word [0x9370], cx
    lea esp, [ebp - 0x10]
    pop edi
    pop esi
    pop ecx
    pop ebx
    pop ebp
    ret

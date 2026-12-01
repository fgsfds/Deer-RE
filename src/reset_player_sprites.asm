bits 32
org 0x2dca4

%define RESTORE_PLAYER_REGISTERS 0x2d729
%define RESET_WEAPONS 0x2cfa4
%define RESET_INVENTORY 0x2d098
%define LOAD_BOARD 0x30790
%define FLUSH_PERMS 0x47f72
%define SEND_PACKET 0x300b0
%define GET_PACKETS 0x11fb0
%define OPEN_GAME_FILE 0x310bf
%define READ_GAME_FILE 0x31201
%define CLOSE_GAME_FILE 0x313c4
%define PRINT_NOTICE 0x5130c
%define GAME_EXIT 0x14f28
%define SPAWN 0x15ee0
%define KRAND 0x46fa0
%define ROTATE_SPRITE 0x47f83
%define new_game 0x2db2c
%define generate_sprite_remaps 0x2e2bc
%define clear_frags 0x2e200
%define reset_time_vars 0x2e27c
%define get_sound 0x2e784
%define precache_necessary_sounds 0x2e798
%define wait_for_everybody 0x2e5ec

    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, strict dword 0x764
    mov byte [ebp - 0x18], al
    push byte 0xa
    push byte 0
    push byte 0
    mov eax, dword [0x8c0a2]
    push byte 0
    sar eax, 0x10
    push eax
    push byte 0
    push byte 0
    mov ecx, dword [0x8c02c]
    mov ebx, dword [0x8c028]
    push byte 0
    mov edx, dword [0x8c024]
    mov eax, dword [0x8c0a8]
    push dword 0xf05
    sar eax, 0x10
    call 0x15c74
    cmp dword [0xbffab], 2
    je near loc_2de37
    xor edx, edx
    mov word [ebp - 0x20], dx
loc_2dd03:
    mov edx, dword [ebp - 0x22]
    sar edx, 0x10
    imul eax, edx, strict dword 0x623
    mov al, byte [eax + 0x8c36a]
    mov ebx, dword [0xbffe3]
    mov byte [edx + ebp - 0x38], al
    cmp ebx, 1
    jle near loc_2de25
    cmp dword [0xbfb4b], 1
    jne near loc_2de25
    cmp word [0xbfaff], 0
    jl near loc_2de25
    xor eax, eax
loc_2dd45:
    mov ecx, dword [ebp - 0x22]
    sar ecx, 0x10
    imul ebx, ecx, strict dword 0x623
    imul ecx, ecx, 0x74
    movsx edx, ax
    lea esi, [nosplit edx*2]
    lea edi, [ebx + esi]
    mov dword [ebp - 0x28], edi
    lea edi, [ecx + esi]
    mov esi, dword [ebp - 0x28]
    mov si, word [esi + 0x8c0b0]
    inc eax
    mov word [edi + ebp - 0x750], si
    lea esi, [ecx + edx]
    mov dl, byte [edx + ebx + 0x8c36b]
    mov byte [esi + ebp - 0x72c], dl
    cmp ax, strict word 0x11
    jl short loc_2dd45
    mov ax, word [ebx + 0x8c334]
    mov word [ecx + ebp - 0x754], ax
    mov ax, word [ebx + 0x8c0d8]
    mov word [ecx + ebp - 0x752], ax
    mov al, byte [ebx + 0x8c360]
    mov byte [ecx + ebp - 0x71b], al
    mov ax, word [ebx + 0x8c102]
    mov word [ecx + ebp - 0x718], ax
    mov ax, word [ebx + 0x8c332]
    mov word [ecx + ebp - 0x716], ax
    mov ax, word [ebx + 0x8c0e2]
    mov word [ecx + ebp - 0x714], ax
    mov ax, word [ebx + 0x8c330]
    mov word [ecx + ebp - 0x712], ax
    mov ax, word [ebx + 0x8c11c]
    mov word [ecx + ebp - 0x710], ax
    mov ax, word [ebx + 0x8c32e]
    mov word [ecx + ebp - 0x70e], ax
    mov ax, word [ebx + 0x8c346]
    mov word [ecx + ebp - 0x70c], ax
loc_2de25:
    mov ebx, dword [ebp - 0x20]
    inc ebx
    mov word [ebp - 0x20], bx
    cmp bx, 0x10
    jl near loc_2dd03
loc_2de37:
    mov esi, 1
    xor eax, eax
    mov edi, 0x8be10
    call 0x2ca60
loc_2de48:
    movsx eax, si
    imul eax, eax, strict dword 0x623
    push byte 4
    mov ecx, 0x3474
    mov ebx, 0x623
    mov edx, edi
    push dword 0x335
    add eax, edi
    inc esi
    call 0x5e9ab
    cmp si, 0x10
    jl short loc_2de48
    cmp dword [0xbffab], 2
    je near loc_2dfbb
    xor edi, edi
    mov word [ebp - 0x24], di
loc_2de85:
    mov edx, dword [ebp - 0x26]
    sar edx, 0x10
    imul eax, edx, strict dword 0x623
    mov dl, byte [edx + ebp - 0x38]
    mov edi, dword [0xbffe3]
    mov byte [eax + 0x8c36a], dl
    cmp edi, 1
    jle near loc_2dfa9
    cmp dword [0xbfb4b], 1
    jne near loc_2dfa9
    cmp word [0xbfaff], 0
    jl near loc_2dfa9
    xor eax, eax
loc_2dec7:
    mov ecx, dword [ebp - 0x26]
    sar ecx, 0x10
    imul ebx, ecx, 0x74
    imul ecx, ecx, strict dword 0x623
    movsx edx, ax
    lea esi, [nosplit edx*2]
    lea edi, [ebx + esi]
    mov dword [ebp - 0x28], edi
    lea edi, [ecx + esi]
    mov esi, dword [ebp - 0x28]
    mov si, word [esi + ebp - 0x750]
    inc eax
    mov word [edi + 0x8c0b0], si
    lea esi, [ebx + edx]
    lea edi, [ecx + edx]
    mov dl, byte [esi + ebp - 0x72c]
    mov byte [edi + 0x8c36b], dl
    cmp ax, strict word 0x11
    jl short loc_2dec7
    mov ax, word [ebx + ebp - 0x754]
    mov word [ecx + 0x8c334], ax
    mov ax, word [ebx + ebp - 0x752]
    mov word [ecx + 0x8c0d8], ax
    mov al, byte [ebx + ebp - 0x71b]
    mov byte [ecx + 0x8c360], al
    mov ax, word [ebx + ebp - 0x718]
    mov word [ecx + 0x8c102], ax
    mov ax, word [ebx + ebp - 0x716]
    mov word [ecx + 0x8c332], ax
    mov ax, word [ebx + ebp - 0x714]
    mov word [ecx + 0x8c0e2], ax
    mov ax, word [ebx + ebp - 0x712]
    mov word [ecx + 0x8c330], ax
    mov ax, word [ebx + ebp - 0x710]
    mov word [ecx + 0x8c11c], ax
    mov ax, word [ebx + ebp - 0x70e]
    mov word [ecx + 0x8c32e], ax
    mov ax, word [ebx + ebp - 0x70c]
    mov word [ecx + 0x8c346], ax
loc_2dfa9:
    mov eax, dword [ebp - 0x24]
    inc eax
    mov word [ebp - 0x24], ax
    cmp ax, strict word 0x10
    jl near loc_2de85
loc_2dfbb:
    mov ecx, 9
    xor ah, ah
    mov si, word [0x216fa0]
    mov byte [0xc004a], ah
    mov word [0x99e8], cx
    mov cx, word [0xcf658]
    test si, si
    jl near loc_2e1f3
loc_2dfe6:
    movsx eax, si
    mov dx, word [nosplit eax*2 + 0x18cf68]
    imul eax, eax, 0x2c
    mov dword [ebp - 0x1c], edx
    mov edx, 0x191368
    mov bl, byte [0xc004a]
    add edx, eax
    cmp bl, 0x10
    jne short loc_2e013
    mov eax, 0x3480
    call GAME_EXIT
loc_2e013:
    xor ebx, ebx
    mov bl, byte [0xc004a]
    shl ebx, 4
    mov eax, dword [edx]
    mov dword [ebx + 0x8bd10], eax
    mov eax, dword [edx + 4]
    mov dword [ebx + 0x8bd14], eax
    mov eax, dword [edx + 8]
    mov dword [ebx + 0x8bd18], eax
    mov ax, word [edx + 0x1c]
    mov word [ebx + 0x8bd1c], ax
    mov ax, word [edx + 0x18]
    mov word [ebx + 0x8bd1e], ax
    inc byte [0xc004a]
    test cx, cx
    jl near loc_2e1df
    mov byte [edx + 0x10], 0
    mov byte [edx + 0x14], 0x18
    mov byte [edx + 0x15], 0x11
    mov word [edx + 0xc], 0x101
    mov byte [edx + 0x16], 0
    mov byte [edx + 0x12], 0x40
    mov al, byte [ebp - 0x18]
    mov word [edx + 0x1e], si
    test al, 8
    je short loc_2e097
    movsx eax, cx
    imul eax, eax, strict dword 0x623
    mov bx, word [eax + 0x8c0ae]
    test bx, bx
    jne short loc_2e0b3
loc_2e097:
    movsx eax, cx
    imul ebx, eax, strict dword 0x623
    mov ax, word [0xbf378]
    mov word [ebx + 0x8c0ae], ax
    mov word [edx + 0x2a], ax
    jmp short loc_2e0b7
loc_2e0b3:
    mov word [edx + 0x2a], bx
loc_2e0b7:
    mov eax, dword [0xbfafd]
    sar eax, 0x10
    mov word [edx + 0x22], cx
    cmp eax, -1
    jne short loc_2e125
    cmp byte [edx + 0x11], 0
    jne short loc_2e10b
    movsx edi, cx
    imul ebx, edi, strict dword 0x623
    mov al, byte [0x99e8]
    mov byte [ebx + 0x8c384], al
    mov byte [edx + 0x11], al
    mov byte [edi + 0xbf778], al
    mov di, word [0x99e8]
    inc edi
    mov word [0x99e8], di
    cmp di, 0x11
    jne short loc_2e13d
    mov word [0x99e8], 9
    jmp short loc_2e13d
loc_2e10b:
    movsx eax, cx
    imul edi, eax, strict dword 0x623
    mov bl, byte [edx + 0x11]
    mov byte [eax + 0xbf778], bl
    mov byte [edi + 0x8c384], bl
    jmp short loc_2e13d
loc_2e125:
    movsx edi, cx
    imul eax, edi, strict dword 0x623
    mov bl, byte [edi + 0xbf778]
    mov byte [eax + 0x8c384], bl
    mov byte [edx + 0x11], bl
loc_2e13d:
    movsx edi, cx
    imul ebx, edi, strict dword 0x623
    mov word [ebx + 0x8c33c], cx
    movsx ecx, si
    imul ecx, ecx, 0x47
    mov word [ebx + 0x8c108], si
    mov word [ecx + 0x2043f], si
    mov eax, dword [edx]
    mov dword [ebx + 0x8c024], eax
    mov dword [ebx + 0x8c048], eax
    mov dword [ebx + 0x8c040], eax
    mov dword [ecx + 0x2045b], eax
    mov eax, dword [edx + 4]
    mov dword [ebx + 0x8c028], eax
    mov dword [ebx + 0x8c04c], eax
    mov dword [ebx + 0x8c044], eax
    mov dword [ecx + 0x2045f], eax
    mov eax, dword [edx + 8]
    mov dword [ebx + 0x8c02c], eax
    mov dword [ebx + 0x8c050], eax
    mov dword [ecx + 0x20463], eax
    mov ax, word [edx + 0x1c]
    mov word [ebx + 0x8c0a4], ax
    mov word [ebx + 0x8c0a6], ax
    add ebx, strict dword 0x8be10
    mov ecx, dword [edx + 4]
    mov eax, dword [edx]
    add ebx, strict dword 0x29a
    mov edx, ecx
    call 0x4500f
    mov cx, word [nosplit edi*2 + 0xcf540]
    jmp short loc_2e1e7
loc_2e1df:
    movsx eax, si
    call 0x40ecd
loc_2e1e7:
    mov esi, dword [ebp - 0x1c]
    test si, si
    jge near loc_2dfe6
loc_2e1f3:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

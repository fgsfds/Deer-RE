bits 32
org 0x2e5ec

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
    cmp word [0xcf65c], 2
    jl near 0x2d729
    mov dl, 0xfa
    xor ah, ah
    mov ecx, dword [0xcf656]
    mov byte [0xc6c5a], ah
    sar ecx, 0x10
    mov byte [0x8ba80], dl
    test ecx, ecx
    jl short loc_2e648
loc_2e61d:
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    cmp ecx, eax
    je short loc_2e63a
    mov ebx, 1
    mov edx, 0x8ba80
    mov eax, ecx
    call SEND_PACKET
loc_2e63a:
    mov ecx, dword [nosplit ecx*2 + 0xcf53e]
    sar ecx, 0x10
    test ecx, ecx
    jge short loc_2e61d
loc_2e648:
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    inc byte [eax + 0x7f390]
    cmp byte [0x21ebd1], 0
    je short loc_2e66e
loc_2e65f:
    mov byte [0xc6c5a], 1
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_2e66e:
    call GET_PACKETS
    mov eax, dword [0xcf656]
    sar eax, 0x10
    test eax, eax
    jl short loc_2e6a4
loc_2e67f:
    mov edx, dword [0xcf65c]
    sar edx, 0x10
    mov bl, byte [eax + 0x7f390]
    cmp bl, byte [edx + 0x7f390]
    jb short loc_2e6a4
    mov eax, dword [nosplit eax*2 + 0xcf53e]
    sar eax, 0x10
    test eax, eax
    jge short loc_2e67f
loc_2e6a4:
    test eax, eax
    jl near 0x2d729
    cmp byte [0x21ebd1], 0
    jne short loc_2e65f
    jmp short loc_2e66e
    nop
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    sub esp, 4
    mov dword [ebp - 0x10], eax
    mov ecx, dword [0x216f7c]
    mov byte [0xa6ab0], 9
    mov al, byte [ebp - 0x10]
    mov byte [0xa6ab1], al
    mov eax, dword [ebp - 0x10]
    and eax, strict dword 0xff00
    sar eax, 8
    mov byte [0xa6ab2], al
    mov eax, dword [ebp - 0x10]
    and eax, strict dword 0xff0000
    sar eax, 0x10
    mov byte [0xa6ab3], al
    mov eax, dword [ebp - 0x10]
    and eax, strict dword 0x7f000000
    sar eax, 0x18
    mov byte [0xa6ab4], al
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    add eax, eax
    cmp word [eax + 0xcf540], 0
    jge short loc_2e724
    mov eax, dword [0xcf656]
    jmp short loc_2e72a
loc_2e724:
    mov eax, dword [eax + 0xcf53e]
loc_2e72a:
    sar eax, 0x10
    mov ebx, 5
    mov edx, 0xa6ab0
    call SEND_PACKET
    mov edx, 0xffffffff
    mov dword [0xbd6f4], edx
    cmp edx, dword [0xbd6f4]
    jne short loc_2e76e
loc_2e74f:
    cmp ecx, dword [0x216f7c]
    jg short loc_2e765
    call GET_PACKETS
    mov ecx, dword [0x216f7c]
    add ecx, 8
loc_2e765:
    cmp dword [0xbd6f4], -1
    je short loc_2e74f
loc_2e76e:
    mov eax, dword [ebp - 0x10]
    cmp eax, dword [0xbd6f4]
    setne al
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    db 0x8b, 0xc0            ; mov eax, eax alignment


bits 32
org 0x2eb18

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
%define reset_player_sprites 0x2dca4

    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push edi
    mov ecx, 1
    mov edi, 0x19000
    xor edx, edx
    xor ah, ah
    mov dword [0xbcca8], edx
    mov dword [0xbccbc], edx
    mov byte [0xc0038], ah
    mov dword [0x93ac], ecx
    mov dword [0xbcd40], edx
    mov dword [0xbf390], edx
    mov dword [0xbd70c], edx
    mov dword [0xbd710], edx
    mov dword [0xbd724], edx
    mov dword [0xbd720], edx
    mov dword [0xbd718], edx
    mov dword [0xbd71c], edx
    mov dword [0xbcc98], edx
    mov ecx, 0x40
    xor eax, eax
    mov dword [0xbcc9c], edx
    cmp ecx, 4
    jae short loc_2eb9a
    test cl, 1
    je short loc_2eb93
    stosb
loc_2eb93:
    shr ecx, 1
    db 0xf3, 0x66, 0xab    ; rep stosw with Watcom prefix order
    jmp short loc_2ebc5
loc_2eb9a:
    test edi, 1
    je short loc_2eba4
    stosb
    dec ecx
loc_2eba4:
    test edi, 2
    je short loc_2ebb1
    stosw
    sub ecx, 2
loc_2ebb1:
    mov ebx, ecx
    shr ecx, 2
    rep stosd
    test bl, 2
    je short loc_2ebbf
    stosw
loc_2ebbf:
    test bl, 1
    je short loc_2ebc5
    stosb
loc_2ebc5:
    mov ecx, 0xa
    mov edi, 0xbf530
    xor eax, eax
    cmp ecx, 4
    jae short loc_2ebe3
    test cl, 1
    je short loc_2ebdc
    stosb
loc_2ebdc:
    shr ecx, 1
    db 0xf3, 0x66, 0xab    ; rep stosw with Watcom prefix order
    jmp short loc_2ec0e
loc_2ebe3:
    test edi, 1
    je short loc_2ebed
    stosb
    dec ecx
loc_2ebed:
    test edi, 2
    je short loc_2ebfa
    stosw
    sub ecx, 2
loc_2ebfa:
    mov ebx, ecx
    shr ecx, 2
    rep stosd
    test bl, 2
    je short loc_2ec08
    stosw
loc_2ec08:
    test bl, 1
    je short loc_2ec0e
    stosb
loc_2ec0e:
    mov ecx, 0xa0
    mov edi, 0xb8bf0
    xor eax, eax
    cmp ecx, 4
    jae short loc_2ec2c
    test cl, 1
    je short loc_2ec25
    stosb
loc_2ec25:
    shr ecx, 1
    db 0xf3, 0x66, 0xab    ; rep stosw with Watcom prefix order
    jmp short loc_2ec57
loc_2ec2c:
    test edi, 1
    je short loc_2ec36
    stosb
    dec ecx
loc_2ec36:
    test edi, 2
    je short loc_2ec43
    stosw
    sub ecx, 2
loc_2ec43:
    mov ebx, ecx
    shr ecx, 2
    rep stosd
    test bl, 2
    je short loc_2ec51
    stosw
loc_2ec51:
    test bl, 1
    je short loc_2ec57
    stosb
loc_2ec57:
    mov ecx, 0xa000
    mov edi, 0x9beb0
    xor eax, eax
    cmp ecx, 4
    jae short loc_2ec75
    test cl, 1
    je short loc_2ec6e
    stosb
loc_2ec6e:
    shr ecx, 1
    db 0xf3, 0x66, 0xab    ; rep stosw with Watcom prefix order
    jmp short loc_2eca0
loc_2ec75:
    test edi, 1
    je short loc_2ec7f
    stosb
    dec ecx
loc_2ec7f:
    test edi, 2
    je short loc_2ec8c
    stosw
    sub ecx, 2
loc_2ec8c:
    mov ebx, ecx
    shr ecx, 2
    rep stosd
    test bl, 2
    je short loc_2ec9a
    stosw
loc_2ec9a:
    test bl, 1
    je short loc_2eca0
    stosb
loc_2eca0:
    mov ecx, 0x10
    mov edi, 0x67438
    xor eax, eax
    rep stosd
    mov ecx, 0x10
    mov edi, 0x1c040
    rep stosd
    mov ax, word [0xcf658]
    test ax, ax
    jl short loc_2ecdc
loc_2ecc5:
    cwde
    xor ebx, ebx
    mov dword [nosplit eax*4 + 0x19000], ebx
    mov ax, word [nosplit eax*2 + 0xcf540]
    test ax, ax
    jge short loc_2ecc5
loc_2ecdc:
    lea esp, [ebp - 0x10]
    pop edi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

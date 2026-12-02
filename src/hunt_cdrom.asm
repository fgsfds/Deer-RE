bits 32
org 0x5a2e2

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define ROTATE_SPRITE 0x47f83
%define HITSCAN 0x414ef
%define INSERT_SPRITE 0x40d50
%define CHANGE_SPRITE_SECT 0x410f9

    times 14 db 0    ; Alignment
    mov eax, 0x5254
    call PRINT_NOTICE
    mov eax, 0x5260
    jmp near 0x14f28
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push dword 0x4a2f0
    call 0x61ee1
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    times 4 db 0    ; Alignment
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push esi
    sub esp, 0x28
    mov esi, eax
    mov ecx, edx
    mov ebx, 0x1c
    lea eax, [ebp - 0x34]
    xor edx, edx
    call 0x61915
    lea eax, [ebp - 0x18]
    mov edx, 0x300
    call 0x6195f
    xor ebx, ebx
    movsx eax, si
    mov dword [ebp - 0x34], edx
    mov dword [ebp - 0x30], eax
    mov edx, ds
    mov eax, ecx
    mov dword [ebp - 0x2c], ebx
    mov word [ebp - 0x18], dx
    mov dword [ebp - 0x20], ecx
    mov word [ecx + 0x2e], 0
    mov word [ecx + 0x20], 0
    lea ebx, [ebp - 0x34]
    mov ax, word [ecx + 0x2e]
    lea edx, [ebp - 0x34]
    mov word [ecx + 0x30], ax
    lea ecx, [ebp - 0x18]
    mov eax, 0x31
    call 0x61278
    lea esp, [ebp - 0xc]
    pop esi
    pop ecx
    pop ebx
    pop ebp
    ret
    lea eax, [byte eax + 0]
    push ebp
    mov ebp, esp
    push ebx
    sub esp, 0x1c
    mov dword [ebp - 0x20], 0x100
    movsx edx, ax
    add edx, 0x10
    mov eax, edx
    sar edx, 0x1f
    shl edx, 4
    db 0x1b, 0xc2    ; Watcom encoding of sbb eax, edx
    sar eax, 4
    lea ebx, [ebp - 0x20]
    lea edx, [ebp - 0x20]
    mov dword [ebp - 0x1c], eax
    mov eax, 0x31
    call 0x6125b
    cmp dword [ebp - 8], 0
    jne short loc_5a3ed
    mov eax, dword [ebp - 0x20]
    xor edx, edx
    mov word [0x21ea9a], ax
    xor eax, eax
    mov word [0x21ea96], dx
    mov ax, word [ebp - 0x20]
    mov edx, ds
    shl eax, 4
    jmp short loc_5a3f1
loc_5a3ed:
    xor edx, edx
    xor eax, eax
loc_5a3f1:
    lea esp, [ebp - 4]
    pop ebx
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    push ebx
    push edx
    sub esp, 0x1c
    mov ebx, 0x1c
    lea eax, [ebp - 0x24]
    xor edx, edx
    call 0x61915
    mov edx, 0x101
    xor eax, eax
    lea ebx, [ebp - 0x24]
    mov ax, word [0x21ea98]
    mov dword [ebp - 0x24], edx
    lea edx, [ebp - 0x24]
    mov dword [ebp - 0x18], eax
    mov eax, 0x31
    call 0x6125b
    cmp dword [ebp - 0xc], 0
    jne short loc_5a44f
    xor edx, edx
    mov word [0x21ea9a], dx
    mov word [0x21ea96], dx
    mov word [0x21ea98], dx
loc_5a44f:
    lea esp, [ebp - 8]
    pop edx
    pop ebx
    pop ebp
    ret
    db 0x8b, 0xc0            ; mov eax, eax alignment
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push edi
    mov ebx, 0x32
    mov eax, 0x21ea64
    xor edx, edx
    xor ecx, ecx
    mov dword [0xabb8], edx
    call 0x61915
    mov ebx, 0x1500
    mov edx, 0x21ea64
    mov eax, 0x2f
    mov dword [0x21ea74], ecx
    mov dword [0x21ea80], ebx
    call 0x5a320
    cmp dword [0x21ea80], 0
    je short loc_5a4e4
    mov ebx, 0x32
    mov eax, 0x21ea64
    xor edx, edx
    mov edi, 0x150c
    call 0x61915
    mov edx, 0x21ea64
    mov eax, 0x2f
    mov dword [0x21ea80], edi
    call 0x5a320
    mov eax, dword [0x21ea74]
    shr eax, 8
    cmp al, 2
    jb short loc_5a4e4
    mov eax, 1
    mov dword [0xabb8], eax
    jmp short loc_5a4e6
loc_5a4e4:
    xor eax, eax
loc_5a4e6:
    lea esp, [ebp - 0x10]
    pop edi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    mov ecx, eax
    mov eax, 0x800
    call 0x5a394
    test eax, eax
    jne short loc_5a50f
    test dx, dx
    je near loc_5a588
loc_5a50f:
    mov ebx, 0x32
    mov eax, 0x21ea64
    xor edx, edx
    call 0x61915
    xor eax, eax
    mov ax, cx
    mov edx, 0x1505
    mov dword [0x21ea7c], eax
    mov ax, word [0x21ea9a]
    xor ebx, ebx
    mov word [0x21ea86], ax
    xor eax, eax
    mov dword [0x21ea80], edx
    mov ax, word [0x21ea96]
    mov edx, 0x21ea64
    mov dword [0x21ea74], eax
    mov eax, 0x2f
    mov dword [0x21ea78], ebx
    call 0x5a320
    call 0x5a3f8
    cmp word [0x21ea84], 0
    je short loc_5a588
    mov ecx, dword [0x21ea80]
    cmp ecx, 0xf
    je short loc_5a584
    cmp ecx, 0x15
    jne short loc_5a588
loc_5a584:
    xor eax, eax
    jmp short loc_5a58d
loc_5a588:
    mov eax, 1
loc_5a58d:
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    lea eax, [byte eax + 0]
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    cmp dword [0xabb8], 0
    jne short loc_5a5ac
    xor eax, eax
    jmp short loc_5a5f4
loc_5a5ac:
    mov esi, 0x21ea64
    xor ecx, ecx
loc_5a5b3:
    mov ebx, 0x32
    mov eax, esi
    xor edx, edx
    call 0x61915
    mov ebx, 0x150b
    mov eax, 0x2f
    mov dword [0x21ea7c], ecx
    mov edx, esi
    mov dword [0x21ea80], ebx
    inc ecx
    call 0x5a320
    mov al, byte [0x21ea80]
    mov byte [ecx + 0x21ea47], al
    cmp ecx, 0x1a
    jl short loc_5a5b3
    mov eax, 1
loc_5a5f4:
    lea esp, [ebp - 0x10]
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    lea eax, [byte eax + 0]
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    sub esp, 8
    mov esi, eax
    lea eax, [ebp - 0x14]
    xor edx, edx
    xor ebx, ebx
    xor ecx, ecx
    mov dword [ebp - 0x14], edx
    mov dword [ebp - 0x18], edx
    call 0x61f9c
loc_5a620:
    cmp byte [ebx + 0x21ea48], 0
    je short loc_5a65b
    xor eax, eax
    mov ax, bx
    call 0x5a4f0
    test eax, eax
    je short loc_5a65b
    lea edx, [ebp - 0x18]
    lea eax, [ebx + 1]
    call 0x61fb0
    push byte 0
    push esi
    call 0x61340
    add esp, 8
    test eax, eax
    jl short loc_5a65b
    call 0x616ad
    mov ecx, 1
loc_5a65b:
    inc ebx
    cmp ebx, 0x1a
    jl short loc_5a620
    lea edx, [ebp - 0x18]
    mov eax, dword [ebp - 0x14]
    call 0x61fb0
    mov eax, ecx
    lea esp, [ebp - 0x10]
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    nop

check_game_cd:
    push ebp
    mov ebp, esp
    call 0x5a458
    call 0x5a598
    mov eax, 0x52a0
    call 0x5a600
    mov edx, eax
    test eax, eax
    jne short loc_5a6f4
loc_5a695:
    call 0x61fc4
    test eax, eax
    je short loc_5a6a5
    call 0x61fdb
    jmp short loc_5a695
loc_5a6a5:
    push dword 0x52b0
    call 0x5ac04
    add esp, 4
    push dword 0x52c0
    call 0x5ac04
    add esp, 4
    push dword 0x52f8
    call 0x5ac04
    add esp, 4
    push dword 0x531c
    call 0x5ac04
    add esp, 4
    call 0x61ead
loc_5a6de:
    call 0x61fc4
    test eax, eax
    je short loc_5a6de
    push dword 0x5334
    call 0x5ac04
    add esp, 4
loc_5a6f4:
    mov eax, edx
    mov esp, ebp
    pop ebp
    ret
    push ebp
    mov ebp, esp
    push esi
    push edi
    mov edi, eax
    mov esi, edx
    push ecx
    push dword [ebp + 8]
    push ebx
    call 0x5d8a9
    push byte 0x17
    call 0x62160
    call 0x6211f
    test al, al
    je short loc_5a748
    push esi
    push dword [0xb71b]
    push byte 0
    call 0x6224c
    test eax, eax
    jne short loc_5a748
    push edi
    push esi
    mov eax, esi
    call 0x61c2a
    inc eax
    push eax
    push byte 4
    push dword 0x8017
    push byte 0
    call 0x6236d
loc_5a748:
    mov edx, esi
    mov eax, edi
    call 0x62682
    mov esi, eax
    call 0x621c6
    mov eax, esi
    lea esp, [ebp - 8]
    pop edi
    pop esi
    pop ebp
    ret 4
    times 13 db 0    ; Object alignment

bits 32
org 0x53194

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4
%define random_keep_dispatch 0x5317c

randomize_hunt_population:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    mov edx, dword [0xa2f0]
    mov eax, edx
    cmp edx, 5
    ja near loc_532b9
    jmp dword [cs:nosplit eax*4 + random_keep_dispatch - 0x10000]
loc_531b3:
    cmp byte [0x21ebef], 0
    je near loc_532b9
    xor bh, bh
    mov byte [0x21ebef], bh
    inc edx
    mov dword [0xa2f0], edx
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_531d7:
    cmp byte [0x21ebe9], 0
    je near loc_532b9
    xor ch, ch
    mov byte [0x21ebe9], ch
    inc edx
    mov dword [0xa2f0], edx
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_531fb:
    cmp byte [0x21ebe8], 0
    je near loc_532b9
    xor bh, bh
    mov byte [0x21ebe8], bh
    inc edx
    mov dword [0xa2f0], edx
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_5321f:
    cmp byte [0x21ebe3], 0
    je near loc_532b9
    xor ch, ch
    mov byte [0x21ebe3], ch
    inc edx
    mov dword [0xa2f0], edx
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_53243:
    cmp byte [0x21ebf5], 0
    je short loc_532b9
    xor bh, bh
    mov byte [0x21ebf5], bh
    inc edx
    mov dword [0xa2f0], edx
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_53263:
    cmp byte [0x21ebd2], 0
    je short loc_5327d
    xor dl, dl
    mov byte [0x21ebd2], dl
    xor byte [0xa2f4], 1
    xor edx, edx
loc_5327d:
    cmp byte [0x21ebd3], 0
    je short loc_5329b
    xor bh, bh
    mov byte [0x21ebd3], bh
    mov dword [0xa2f0], edx
    call 0x57ac0
    xor edx, edx
loc_5329b:
    cmp byte [0x21ebd4], 0
    je short loc_532b9
    xor ch, ch
    mov byte [0x21ebd4], ch
    mov dword [0xa2f0], edx
    call 0x15224
    xor edx, edx
loc_532b9:
    mov dword [0xa2f0], edx
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

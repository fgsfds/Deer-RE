bits 32
org 0x529f0

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4

limit_sprite_count:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push esi
    push edi
    sub esp, 0x10
    mov dword [ebp - 0x14], eax
    mov dword [ebp - 0x1c], edx
    xor edx, edx
    mov dword [ebp - 0x18], edx
loc_52a05:
    mov ebx, dword [ebp - 0x14]
    xor ecx, ecx
    xor edx, edx
loc_52a0c:
    cmp bx, word [edx + 0x191376]
    jne short loc_52a16
    inc ecx
loc_52a16:
    add edx, 0x2c
    cmp edx, strict dword 0x2c000
    jne short loc_52a0c
    cmp ecx, dword [ebp - 0x1c]
    jbe near loc_52aad
    xor esi, esi
loc_52a2c:
    cmp dword [ebp - 0x18], 0
    jne short loc_52a3b
    mov ebx, 0xfff
    sub ebx, esi
    jmp short loc_52a3d
loc_52a3b:
    mov ebx, esi
loc_52a3d:
    movsx eax, bx
    imul edi, ebx, 0x2c
    mov edx, 0x4258
    call 0x513b8
    mov edx, dword [ebp - 0x14]
    cmp dx, word [edi + 0x191376]
    jne short loc_52a88
    call 0x50fe0
    mov edx, eax
    mov dword [ebp - 0x20], 0x100
    sar edx, 0x1f
    idiv dword [ebp - 0x20]
    cmp edx, 0x20
    jge short loc_52a88
    xor eax, eax
    mov word [edi + 0x191376], ax
    mov eax, ebx
    dec ecx
    call 0x40ecd
    cmp ecx, dword [ebp - 0x1c]
    jbe short loc_52aad
loc_52a88:
    inc esi
    cmp esi, strict dword 0x1000
    jb short loc_52a2c
    cmp dword [ebp - 0x18], 0
    jne short loc_52aa3
    mov dword [ebp - 0x18], 1
    jmp near loc_52a05
loc_52aa3:
    xor ebx, ebx
    mov dword [ebp - 0x18], ebx
    jmp near loc_52a05
loc_52aad:
    lea esp, [ebp - 0x10]
    pop edi
    pop esi
    pop ecx
    pop ebx
    pop ebp
    ret

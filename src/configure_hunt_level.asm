bits 32
org 0x527bc

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4
%define level_dispatch 0x52798

configure_hunt_level:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 4
    xor esi, esi
    xor ebx, ebx
    cmp eax, 3
    ja short loc_52811
    jmp dword [cs:nosplit eax*4 + level_dispatch - 0x10000]
loc_527d8:
    mov edi, 0x11
    mov esi, 0xa268
    mov dword [ebp - 0x18], edi
    jmp short loc_52811
loc_527e7:
    mov dword [ebp - 0x18], 0x12
    mov esi, 0xa28a
    jmp short loc_52811
loc_527f5:
    mov ecx, 0x12
    mov esi, 0xa2ae
    mov dword [ebp - 0x18], ecx
    jmp short loc_52811
loc_52804:
    mov edx, 0xe
    mov esi, 0xa2d2
    mov dword [ebp - 0x18], edx
loc_52811:
    test esi, esi
    je short loc_52862
    mov eax, dword [ebp - 0x18]
    xor ecx, ecx
    test eax, eax
    jle short loc_52862
loc_5281e:
    mov ax, word [esi]
    cmp ax, strict word 0x1f4
    jbe short loc_52833
    mov eax, 0x4208
    call PRINT_NOTICE
    jmp short loc_52857
loc_52833:
    test ax, ax
    jbe short loc_52857
    xor edx, edx
    mov dx, ax
    imul eax, edx, 0xd
    cmp dword [eax + 0xbd9c8], 0
    jne short loc_52857
    mov eax, edx
    call 0x2b6c0
    add ebx, dword [nosplit edx*4 + 0x1f350]
loc_52857:
    mov edx, dword [ebp - 0x18]
    inc ecx
    add esi, 2
    cmp ecx, edx
    jl short loc_5281e
loc_52862:
    mov eax, dword [0xcf65c]
    mov edx, 0x4234
    sar eax, 0x10
    call 0x51408
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov eax, dword [eax + 0x8c42f]
    cmp eax, 4
    ja near loc_52972
    jmp dword [cs:nosplit eax*4 + 0x427a8]
loc_52899:
    cmp dword [0xbd9d5], 0
    jne short loc_528b2
    mov eax, 1
    call 0x2b6c0
    add ebx, dword [0x1f354]
loc_528b2:
    cmp dword [0xbd9e2], 0
    jne near loc_52972
    mov eax, 2
    call 0x2b6c0
    add ebx, dword [0x1f358]
    jmp near loc_52972
loc_528d4:
    cmp dword [0xbda09], 0
    jne short loc_528ed
    mov eax, 5
    call 0x2b6c0
    add ebx, dword [0x1f364]
loc_528ed:
    cmp dword [0xbda16], 0
    jne near loc_52972
    mov eax, 6
    call 0x2b6c0
    add ebx, dword [0x1f368]
    jmp short loc_52972
loc_5290c:
    cmp dword [0xbd9ef], 0
    jne short loc_52925
    mov eax, 3
    call 0x2b6c0
    add ebx, dword [0x1f35c]
loc_52925:
    cmp dword [0xbd9fc], 0
    jne short loc_52972
    mov eax, 4
    call 0x2b6c0
    add ebx, dword [0x1f360]
    jmp short loc_52972
loc_52940:
    cmp dword [0xbda23], 0
    jne short loc_52959
    mov eax, 7
    call 0x2b6c0
    add ebx, dword [0x1f36c]
loc_52959:
    cmp dword [0xbda30], 0
    jne short loc_52972
    mov eax, 8
    call 0x2b6c0
    add ebx, dword [0x1f370]
loc_52972:
    cmp dword [0xbdec2], 0
    jne short loc_5298b
    mov eax, 0x62
    call 0x2b6c0
    add ebx, dword [0x1f4d8]
loc_5298b:
    cmp dword [0xbdecf], 0
    jne short loc_529a4
    mov eax, 0x63
    call 0x2b6c0
    add ebx, dword [0x1f4d8]
loc_529a4:
    cmp dword [0xbdedc], 0
    jne short loc_529bd
    mov eax, 0x64
    call 0x2b6c0
    add ebx, dword [0x1f4e0]
loc_529bd:
    cmp dword [0xbdee9], 0
    jne short loc_529d6
    mov eax, 0x65
    call 0x2b6c0
    add ebx, dword [0x1f4e4]
loc_529d6:
    mov eax, 0x4248
    mov edx, ebx
    call LOG_NUMBER
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

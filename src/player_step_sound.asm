bits 32
org 0x52308

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4
%define sound_dispatch 0x522d8

player_step_sound:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push esi
    push edi
    sub esp, 4
    mov ebx, eax
    mov esi, edx
    call 0x535ec
    test eax, eax
    jne near loc_52688
    movsx ebx, bx
    mov eax, ebx
    imul ebx, ebx, strict dword 0x623
    mov edx, 0x4144
    call 0x51408
    add ebx, strict dword 0x8be10
    mov edx, 0x4160
    mov eax, ebx
    call 0x5144c
    mov edx, dword [ebx + 0x298]
    sar edx, 0x10
    lea eax, [edx*4]
    add eax, edx
    mov dx, word [nosplit eax*8 + 0x20a08c]
    mov ecx, ebx
    cmp dx, 0x7d3
    jne near loc_523fd
    test esi, esi
    jne short loc_523a1
    mov eax, 5
    call 0x57a40
    cmp eax, 1
    jne near loc_5256a
    mov ax, word [ecx + 0x2f8]
    mov ebx, 0x51
    movsx edx, ax
    xor eax, eax
    mov ax, bx
    jmp near loc_52565
loc_523a1:
    cmp esi, 1
    jne short loc_523d1
    mov eax, 5
    call 0x57a40
    cmp eax, esi
    jne near loc_5256a
    mov ax, word [ecx + 0x2f8]
    mov ebx, 0x50
    movsx edx, ax
    xor eax, eax
    mov ax, bx
    jmp near loc_52565
loc_523d1:
    mov eax, 5
    call 0x57a40
    cmp eax, 1
    jne near loc_5256a
    mov ax, word [ecx + 0x2f8]
    mov ebx, 0x52
    movsx edx, ax
    xor eax, eax
    mov ax, bx
    jmp near loc_52565
loc_523fd:
    test esi, esi
    jne near loc_52483
    mov eax, 5
    call 0x57a40
    cmp eax, 1
    jne near loc_5256a
    mov eax, dword [0xbffeb]
    cmp eax, 3
    ja near loc_5256a
    jmp dword [cs:nosplit eax*4 + sound_dispatch - 0x10000]
loc_5242e:
    mov ax, word [ebx + 0x2f8]
    movsx edx, ax
    mov eax, 9
    jmp near loc_52565
loc_52442:
    mov ax, word [ebx + 0x2f8]
    movsx edx, ax
    mov eax, 0xd
    jmp near loc_52565
loc_52456:
    mov ax, word [ebx + 0x2f8]
    movsx edx, ax
    mov eax, 0x11
    jmp near loc_52565
loc_5246a:
    mov ax, word [ebx + 0x2f8]
    movsx edx, ax
    mov eax, 0x15
    call 0x2c0ac
    jmp near loc_5256a
loc_52483:
    cmp esi, 1
    jne short loc_52502
    mov eax, 5
    call 0x57a40
    cmp eax, esi
    jne near loc_5256a
    mov eax, dword [0xbffeb]
    cmp eax, 3
    ja near loc_5256a
    jmp dword [cs:nosplit eax*4 + 0x422e8]
loc_524b0:
    mov ax, word [ebx + 0x2f8]
    movsx edx, ax
    mov eax, 0xa
    jmp near loc_52565
loc_524c4:
    mov ax, word [ebx + 0x2f8]
    movsx edx, ax
    mov eax, 0xe
    jmp near loc_52565
loc_524d8:
    mov ax, word [ebx + 0x2f8]
    movsx edx, ax
    mov eax, 0x12
    jmp near loc_52565
loc_524ec:
    mov ax, word [ebx + 0x2f8]
    movsx edx, ax
    mov eax, 0x16
    call 0x2c0ac
    jmp short loc_5256a
loc_52502:
    mov eax, 5
    call 0x57a40
    cmp eax, 1
    jne short loc_5256a
    mov eax, dword [0xbffeb]
    cmp eax, 3
    ja short loc_5256a
    jmp dword [cs:nosplit eax*4 + 0x422f8]
loc_52523:
    mov ax, word [ebx + 0x2f8]
    movsx edx, ax
    mov eax, 0xb
    jmp short loc_52565
loc_52534:
    mov ax, word [ebx + 0x2f8]
    movsx edx, ax
    mov eax, 0xf
    jmp short loc_52565
loc_52545:
    mov ax, word [ebx + 0x2f8]
    movsx edx, ax
    mov eax, 0x13
    jmp short loc_52565
loc_52556:
    mov ax, word [ebx + 0x2f8]
    movsx edx, ax
    mov eax, 0x17
loc_52565:
    call 0x2c0ac
loc_5256a:
    mov esi, dword [ecx + 0x298]
    sar esi, 0x10
    mov esi, dword [nosplit esi*2 + 0x21778c]
    sar esi, 0x10
    test esi, esi
    jl near loc_52688
loc_52585:
    imul ebx, esi, 0x2c
    mov eax, dword [nosplit esi*2 + 0x18af66]
    mov edx, 0x417c
    sar eax, 0x10
    add ebx, strict dword 0x191368
    mov dword [ebp - 0x14], eax
    mov eax, ebx
    call 0x513e4
    mov ax, word [ebx + 0xe]
    cmp ax, strict word 0x3e6
    jb short loc_525ca
    cmp ax, strict word 0x3e7
    jbe short loc_525c3
    cmp ax, strict word 0x3ef
    jb short loc_525ca
    cmp ax, strict word 0x3f0
    ja short loc_525ca
loc_525c3:
    mov eax, 1
    jmp short loc_525cc
loc_525ca:
    xor eax, eax
loc_525cc:
    test eax, eax
    je short loc_5262e
    mov eax, dword [ecx + 0x214]
    sub eax, dword [ebx]
    test eax, eax
    jns short loc_525de
    neg eax
loc_525de:
    mov edx, eax
    mov edi, dword [ebx + 4]
    mov eax, dword [ecx + 0x218]
    sub eax, edi
    test eax, eax
    jns short loc_525f1
    neg eax
loc_525f1:
    add edx, eax
    xor eax, eax
    mov al, byte [ebx + 0x12]
    cmp edx, eax
    jge short loc_5262e
    cmp esi, dword [0xa264]
    je near loc_52688
    mov ax, word [ecx + 0x2f8]
    movsx edx, ax
    mov eax, 0x19
    call 0x2c0ac
    mov eax, 0x1000
    call 0x5a250
    mov dword [0xa264], esi
    jmp short loc_52688
loc_5262e:
    mov ax, word [ebx + 0xe]
    cmp ax, strict word 0x3d5
    jb short loc_52645
    cmp ax, strict word 0x3d6
    ja short loc_52645
    mov eax, 1
    jmp short loc_52647
loc_52645:
    xor eax, eax
loc_52647:
    test eax, eax
    je short loc_5267d
    mov eax, dword [ecx + 0x214]
    sub eax, dword [ebx]
    test eax, eax
    jns short loc_52659
    neg eax
loc_52659:
    mov edx, eax
    mov esi, dword [ebx + 4]
    mov eax, dword [ecx + 0x218]
    sub eax, esi
    test eax, eax
    jns short loc_5266c
    neg eax
loc_5266c:
    add eax, edx
    cmp eax, 0x7c
    jge short loc_5267d
    mov eax, 0x800
    call 0x5a250
loc_5267d:
    mov esi, dword [ebp - 0x14]
    test esi, esi
    jge near loc_52585
loc_52688:
    lea esp, [ebp - 0x10]
    pop edi
    pop esi
    pop ecx
    pop ebx
    pop ebp
    ret

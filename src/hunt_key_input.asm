bits 32
org 0x53304

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4
%define prelevel_dispatch 0x532c8

hunt_key_input:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push edi
    sub esp, 0x18
    lea eax, [ebp - 0x28]
    call 0x5d3f4
    cmp byte [0x21ec35], 0
    jne near loc_535d1
    cmp byte [0x21ec08], 0
    jne near loc_535d1
    cmp byte [0x21ec06], 0
    jne near loc_535d1
    cmp byte [0x21ebfa], 0
    jne near loc_535d1
    call 0x53194
    cmp byte [0x21ebd1], 0
    jne short loc_53365
    cmp dword [0xa2f8], 0
    je near loc_5344f
loc_53365:
    cmp byte [0xbfaf4], 0
    jne near loc_5344f
    cmp byte [0xbf575], 0
    jne near loc_5344f
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, dword [eax + 0x8c0e2]
    sar edx, 0x10
    cmp edx, -1
    jne near loc_5344f
    mov dl, byte [eax + 0x8c34c]
    and dl, 1
    cmp dl, 1
    je near loc_5344f
    test byte [eax + 0x8c34c], 0x10
    jne near loc_5344f
    call 0x5f464
    call 0x2c650
    cmp dword [0xbffe3], 2
    jge short loc_533e2
    cmp dword [0xbffab], 2
    je short loc_533e2
    xor dh, dh
    mov byte [0xc0049], dh
loc_533e2:
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    test byte [eax + 0x8c34c], 4
    je short loc_5341e
    cmp dword [0xa2f8], 0
    je short loc_53414
    mov eax, dword [0xa2fa]
    xor edi, edi
    sar eax, 0x10
    mov dword [0xa2f8], edi
    jmp short loc_53419
loc_53414:
    mov eax, 0x32
loc_53419:
    call 0x25758
loc_5341e:
    mov ax, word [0xcf65e]
    mov word [0xbf562], ax
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov bh, byte [eax + 0x8c34c]
    or bh, 1
    xor cl, cl
    mov byte [eax + 0x8c34c], bh
    mov byte [0x21ebd1], cl
loc_5344f:
    cmp byte [0x21ec0b], 0
    je short loc_5349a
    xor al, al
    mov byte [0x21ec0b], al
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov eax, dword [eax + 0x8c42f]
    cmp eax, 4
    ja short loc_5349a
    jmp dword [cs:nosplit eax*4 + prelevel_dispatch - 0x10000]
loc_53480:
    call 0x566e8
    jmp short loc_5349a
loc_53487:
    call 0x55f68
    jmp short loc_5349a
loc_5348e:
    call 0x558d0
    jmp short loc_5349a
loc_53495:
    call 0x56ab0
loc_5349a:
    cmp byte [0x21ec0c], 0
    je short loc_534e6
    xor dl, dl
    mov byte [0x21ec0c], dl
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov eax, dword [eax + 0x8c42f]
    cmp eax, 4
    ja short loc_534e6
    jmp dword [cs:nosplit eax*4 + 0x432dc]
loc_534cc:
    call 0x56780
    jmp short loc_534e6
loc_534d3:
    call 0x56020
    jmp short loc_534e6
loc_534da:
    call 0x55988
    jmp short loc_534e6
loc_534e1:
    call 0x56b3c
loc_534e6:
    cmp byte [0x21ec0d], 0
    je short loc_53532
    xor bl, bl
    mov byte [0x21ec0d], bl
    mov eax, dword [0xcf65c]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov eax, dword [eax + 0x8c42f]
    cmp eax, 4
    ja short loc_53532
    jmp dword [cs:nosplit eax*4 + 0x432f0]
loc_53518:
    call 0x56724
    jmp short loc_53532
loc_5351f:
    call 0x55fcc
    jmp short loc_53532
loc_53526:
    call 0x55934
    jmp short loc_53532
loc_5352d:
    call 0x56ae4
loc_53532:
    cmp byte [0x21ec0e], 0
    je short loc_53556
    xor cl, cl
    mov byte [0x21ec0e], cl
    mov eax, dword [0xcf65c]
    mov edx, dword [0xbffeb]
    sar eax, 0x10
    call 0x598c0
loc_53556:
    cmp byte [0x21ec0f], 0
    je short loc_53570
    xor al, al
    mov byte [0x21ec0f], al
    mov eax, 0x28
    call 0x51c7c
loc_53570:
    cmp byte [0x21ec10], 0
    je short loc_5358b
    xor dl, dl
    mov byte [0x21ec10], dl
    mov eax, 0x2a
    call 0x51c7c
loc_5358b:
    cmp byte [0x21ec11], 0
    je short loc_535a6
    xor bl, bl
    mov byte [0x21ec11], bl
    mov eax, 0x29
    call 0x51c7c
loc_535a6:
    cmp byte [0x21ec12], 0
    je short loc_535c1
    xor cl, cl
    mov byte [0x21ec12], cl
    mov eax, 0x2b
    call 0x51c7c
loc_535c1:
    cmp byte [0x21ebef], 0
    je short loc_535d1
    xor al, al
    mov byte [0x21ebef], al
loc_535d1:
    lea esp, [ebp - 0x10]
    pop edi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

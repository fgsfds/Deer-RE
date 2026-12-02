bits 32
org 0x56cee

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define ROTATE_SPRITE 0x47f83
%define HITSCAN 0x414ef
%define INSERT_SPRITE 0x40d50
%define CHANGE_SPRITE_SECT 0x410f9

    times 2 db 0    ; Alignment
    push ebp
    mov ebp, esp
    push edx
    test eax, eax
    jl short loc_56d05
    mov edx, dword [0x217fcc]
    sar edx, 0x10
    cmp eax, edx
    jl short loc_56d09
loc_56d05:
    xor eax, eax
    jmp short loc_56d0e
loc_56d09:
    mov eax, 1
loc_56d0e:
    lea esp, [ebp - 4]
    pop edx
    pop ebp
    ret
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x18
    mov eax, dword [0xbf560]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, 0x4ac8
    add eax, strict dword 0x8be10
    call 0x5144c
    mov eax, dword [0xbf560]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, 0x8be10
    add edx, eax
    mov eax, dword [0x2175cc]
    sar eax, 0x10
    mov dword [ebp - 0x24], edx
    mov dword [ebp - 0x2c], eax
    test eax, eax
    jl near loc_56e9b
loc_56d67:
    mov eax, dword [ebp - 0x2c]
    mov eax, dword [nosplit eax*2 + 0x18cf66]
    sar eax, 0x10
    mov ecx, dword [ebp - 0x2c]
    mov dword [ebp - 0x20], eax
    imul eax, ecx, 0x2c
    mov edx, 0x191368
    add edx, eax
    mov esi, dword [edx + 8]
    mov dword [ebp - 0x1c], edx
    add esi, strict dword 0x300
    mov ax, word [edx + 0x18]
    mov dword [edx + 8], esi
    test ax, ax
    jl short loc_56da5
    cmp ax, word [0x217fce]
    jl short loc_56daf
loc_56da5:
    mov eax, 0x4ad4
    jmp near loc_56e88
loc_56daf:
    movsx edx, ax
    imul edx, edx, 0x28
    mov eax, dword [ebp - 0x1c]
    mov eax, dword [eax + 8]
    cmp eax, dword [edx + 0x20a070]
    jle near loc_56e8d
    mov edx, dword [ebp - 0x24]
    call 0x50fe0
    and eax, strict dword 0x3fff
    add eax, dword [edx + 0x214]
    lea edi, [eax - 0x2000]
    call 0x50fe0
    and eax, strict dword 0x3fff
    add eax, dword [edx + 0x218]
    mov ebx, 0xffffffff
    lea esi, [eax - 0x2000]
    mov word [ebp - 0x18], bx
    mov eax, 0xfffe7000
    xor ecx, ecx
    mov dword [ebp - 0x28], eax
    jmp short loc_56e3e
loc_56e0b:
    mov ebx, ecx
    mov edx, esi
    mov eax, edi
    call 0x3b442
    test eax, eax
    je short loc_56e3d
    test ecx, ecx
    jl short loc_56e2a
    mov eax, dword [0x217fcc]
    sar eax, 0x10
    cmp ecx, eax
    jl short loc_56e2e
loc_56e2a:
    xor eax, eax
    jmp short loc_56e33
loc_56e2e:
    mov eax, 1
loc_56e33:
    test eax, eax
    je short loc_56e3d
    mov word [ebp - 0x18], cx
    jmp short loc_56e4a
loc_56e3d:
    inc ecx
loc_56e3e:
    mov eax, dword [0x217fcc]
    sar eax, 0x10
    cmp ecx, eax
    jl short loc_56e0b
loc_56e4a:
    mov ecx, dword [ebp - 0x18]
    test cx, cx
    jl short loc_56e8d
    cmp cx, word [0x217fce]
    jge short loc_56e8d
    mov eax, dword [ebp - 0x1c]
    mov dword [eax], edi
    mov edx, dword [ebp - 0x1c]
    mov dword [eax + 4], esi
    mov eax, dword [ebp - 0x28]
    mov dword [edx + 8], eax
    mov edx, dword [ebp - 0x1a]
    mov eax, dword [ebp - 0x2c]
    sar edx, 0x10
    call CHANGE_SPRITE_SECT
    mov eax, dword [ebp - 0x1c]
    cmp cx, word [eax + 0x18]
    je short loc_56e8d
    mov eax, 0x4af4
loc_56e88:
    call PRINT_NOTICE
loc_56e8d:
    mov eax, dword [ebp - 0x20]
    mov dword [ebp - 0x2c], eax
    test eax, eax
    jge near loc_56d67
loc_56e9b:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    lea eax, [byte eax + 0]
    push ebp
    mov ebp, esp
    call 0x56d14
    mov esp, ebp
    pop ebp
    ret
    times 12 db 0    ; Alignment
    push ebp
    mov ebp, esp
    push edx
    mov ax, word [0x2175d0]
    test ax, ax
    jl short loc_56ee9
loc_56ecf:
    movsx edx, ax
    mov ax, word [nosplit edx*2 + 0x18cf68]
    imul edx, edx, 0x2c
    inc word [edx + 0x191392]
    test ax, ax
    jge short loc_56ecf
loc_56ee9:
    lea esp, [ebp - 4]
    pop edx
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    mov ecx, 0xffffffff
    mov ax, word [0x2175d0]
    xor esi, esi
    test ax, ax
    jl short loc_56f52
loc_56f0a:
    movsx edx, ax
    mov bx, word [nosplit edx*2 + 0x18cf68]
    imul edx, edx, 0x2c
    mov di, word [edx + 0x191392]
    cmp cx, di
    jge short loc_56f28
    mov ecx, edi
    mov esi, eax
loc_56f28:
    movsx edx, ax
    imul edx, edx, 0x2c
    mov edx, dword [edx + 0x191390]
    mov edi, dword [0xaab8]
    sar edx, 0x10
    cmp edx, edi
    jle short loc_56f4b
    mov eax, 0x4b0c
    call LOG_NUMBER
loc_56f4b:
    mov eax, ebx
    test bx, bx
    jge short loc_56f0a
loc_56f52:
    mov eax, esi
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    db 0x8b, 0xc0            ; mov eax, eax alignment
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x1c
    mov word [ebp - 0x1c], ax
    xor edx, edx
    mov dword [ebp - 0x24], edx
    mov dword [ebp - 0x28], edx
    mov dword [ebp - 0x2c], edx
    mov dword [ebp - 0x30], edx
    mov edx, dword [ebp - 0x1e]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    mov edi, 0x191368
    shl eax, 2
    mov edx, dword [0xaab8]
    add edi, eax
    cmp edx, dword [0xaab0]
    jle short loc_56fef
    mov eax, dword [edi + 0x16]
    xor edx, edx
    sar eax, 0x10
    call INSERT_SPRITE
    mov word [ebp - 0x18], ax
    test ax, ax
    jl short loc_56fc5
    cmp ax, strict word 0x1000
    jl short loc_56fe7
loc_56fc5:
    mov eax, 0x4b38
    call PRINT_NOTICE
    mov eax, dword [0xaab0]
    mov dword [0xaab8], eax
    mov edx, eax
    mov eax, 0x4b60
    call LOG_NUMBER
    jmp short loc_57012
loc_56fe7:
    inc dword [0xaab0]
    jmp short loc_57012
loc_56fef:
    call 0x56ef0
    mov word [ebp - 0x18], ax
    test ax, ax
    jl short loc_57003
    cmp ax, strict word 0x1000
    jl short loc_57012
loc_57003:
    mov eax, 0x4b84
    call PRINT_NOTICE
    jmp near loc_57136
loc_57012:
    mov ax, word [0x2175d0]
    test ax, ax
    jl short loc_57037
loc_5701d:
    movsx edx, ax
    mov ax, word [nosplit edx*2 + 0x18cf68]
    imul edx, edx, 0x2c
    inc word [edx + 0x191392]
    test ax, ax
    jge short loc_5701d
loc_57037:
    mov edx, dword [ebp - 0x1a]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    mov esi, 0x191368
    shl eax, 2
    add esi, eax
    mov edx, 0x4bb0
    mov eax, esi
    call 0x513e4
    push dword 0x10001
    push dword 0x80
    lea eax, [ebp - 0x30]
    push eax
    lea eax, [ebp - 0x2c]
    mov ecx, dword [edi + 0x16]
    push eax
    lea eax, [ebp - 0x28]
    mov ebx, dword [edi + 8]
    push eax
    lea eax, [ebp - 0x24]
    mov edx, dword [edi + 4]
    push eax
    sar ecx, 0x10
    mov eax, dword [edi]
    call 0x46fb4
    mov edx, dword [edi + 0x16]
    sar edx, 0x10
    lea eax, [edx*4]
    add edx, eax
    shl edx, 3
    mov eax, dword [ebp - 0x2c]
    mov ecx, dword [edx + 0x20a070]
    cmp eax, ecx
    jge short loc_570b3
    lea eax, [ecx - 8]
    mov dword [ebp - 0x2c], eax
loc_570b3:
    mov eax, dword [ebp - 0x1a]
    mov ecx, dword [ebp - 0x2c]
    mov ebx, dword [edi + 4]
    sar eax, 0x10
    mov edx, dword [edi]
    mov dword [ebp - 0x20], eax
    call 0x40b6d
    mov edx, 0x322
    mov eax, dword [ebp - 0x20]
    call 0x41158
    mov ax, word [edi + 0x1c]
    mov word [esi + 0xc], 0x20
    mov word [esi + 0x2a], 0
    mov word [esi + 0x1c], ax
    mov eax, dword [ebp - 0x1c]
    mov edi, dword [0xbffeb]
    mov word [esi + 0x1e], ax
    cmp edi, 3
    setne al
    mov byte [esi + 0x11], 0
    mov byte [esi + 0x16], 0
    mov byte [esi + 0x17], 0
    mov word [esi + 0x20], 0
    mov word [esi + 0x22], 0
    mov word [esi + 0x24], 0
    mov byte [esi + 0x10], 0xe4
    mov byte [esi + 0x14], 0xe
    mov byte [esi + 0x15], 0x12
    xor ah, ah
    mov byte [esi + 0x12], 0x20
    add eax, strict dword 0x1ba8
    mov word [esi + 0xe], ax
loc_57136:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    push ebp
    mov ebp, esp
    push edx
    mov ax, word [0x2175d4]
    test ax, ax
    jl short loc_57169
loc_5714f:
    movsx edx, ax
    mov ax, word [nosplit edx*2 + 0x18cf68]
    imul edx, edx, 0x2c
    inc word [edx + 0x191392]
    test ax, ax
    jge short loc_5714f
loc_57169:
    lea esp, [ebp - 4]
    pop edx
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    mov ecx, 0xffffffff
    mov ax, word [0x2175d4]
    xor esi, esi
    test ax, ax
    jl short loc_571d2
loc_5718a:
    movsx edx, ax
    mov bx, word [nosplit edx*2 + 0x18cf68]
    imul edx, edx, 0x2c
    mov di, word [edx + 0x191392]
    cmp cx, di
    jge short loc_571a8
    mov ecx, edi
    mov esi, eax
loc_571a8:
    movsx edx, ax
    imul edx, edx, 0x2c
    mov edx, dword [edx + 0x191390]
    mov edi, dword [0xaac4]
    sar edx, 0x10
    cmp edx, edi
    jle short loc_571cb
    mov eax, 0x4bc4
    call LOG_NUMBER
loc_571cb:
    mov eax, ebx
    test bx, bx
    jge short loc_5718a
loc_571d2:
    mov eax, esi
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    db 0x8b, 0xc0            ; mov eax, eax alignment
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x1c
    mov word [ebp - 0x1c], ax
    xor edx, edx
    mov dword [ebp - 0x24], edx
    mov dword [ebp - 0x28], edx
    mov dword [ebp - 0x2c], edx
    mov dword [ebp - 0x30], edx
    mov edx, dword [ebp - 0x1e]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    mov edi, 0x191368
    shl eax, 2
    mov edx, dword [0xaac4]
    add edi, eax
    cmp edx, dword [0xaabc]
    jle short loc_5726f
    mov eax, dword [edi + 0x16]
    xor edx, edx
    sar eax, 0x10
    call INSERT_SPRITE
    mov word [ebp - 0x18], ax
    test ax, ax
    jl short loc_57245
    cmp ax, strict word 0x1000
    jl short loc_57267
loc_57245:
    mov eax, 0x4bf0
    call PRINT_NOTICE
    mov eax, dword [0xaabc]
    mov dword [0xaac4], eax
    mov edx, eax
    mov eax, 0x4c18
    call LOG_NUMBER
    jmp short loc_57292
loc_57267:
    inc dword [0xaabc]
    jmp short loc_57292
loc_5726f:
    call 0x57170
    mov word [ebp - 0x18], ax
    test ax, ax
    jl short loc_57283
    cmp ax, strict word 0x1000
    jl short loc_57292
loc_57283:
    mov eax, 0x4c3c
    call PRINT_NOTICE
    jmp near loc_573b6
loc_57292:
    mov ax, word [0x2175d4]
    test ax, ax
    jl short loc_572b7
loc_5729d:
    movsx edx, ax
    mov ax, word [nosplit edx*2 + 0x18cf68]
    imul edx, edx, 0x2c
    inc word [edx + 0x191392]
    test ax, ax
    jge short loc_5729d
loc_572b7:
    mov edx, dword [ebp - 0x1a]
    sar edx, 0x10
    lea eax, [edx*4]
    sub eax, edx
    shl eax, 2
    sub eax, edx
    mov esi, 0x191368
    shl eax, 2
    add esi, eax
    mov edx, 0x4c68
    mov eax, esi
    call 0x513e4
    push dword 0x10001
    push dword 0x80
    lea eax, [ebp - 0x30]
    push eax
    lea eax, [ebp - 0x2c]
    mov ecx, dword [edi + 0x16]
    push eax
    lea eax, [ebp - 0x28]
    mov ebx, dword [edi + 8]
    push eax
    lea eax, [ebp - 0x24]
    mov edx, dword [edi + 4]
    push eax
    sar ecx, 0x10
    mov eax, dword [edi]
    call 0x46fb4
    mov edx, dword [edi + 0x16]
    sar edx, 0x10
    lea eax, [edx*4]
    add edx, eax
    shl edx, 3
    mov eax, dword [ebp - 0x2c]
    mov ecx, dword [edx + 0x20a070]
    cmp eax, ecx
    jge short loc_57333
    lea eax, [ecx - 8]
    mov dword [ebp - 0x2c], eax
loc_57333:
    mov eax, dword [ebp - 0x1a]
    mov ecx, dword [ebp - 0x2c]
    mov ebx, dword [edi + 4]
    sar eax, 0x10
    mov edx, dword [edi]
    mov dword [ebp - 0x20], eax
    call 0x40b6d
    mov edx, 0x324
    mov eax, dword [ebp - 0x20]
    call 0x41158
    mov ax, word [edi + 0x1c]
    mov word [esi + 0xc], 0x20
    mov word [esi + 0x2a], 0
    mov word [esi + 0x1c], ax
    mov eax, dword [ebp - 0x1c]
    mov edi, dword [0xbffeb]
    mov word [esi + 0x1e], ax
    cmp edi, 3
    setne al
    mov byte [esi + 0x11], 0
    mov byte [esi + 0x16], 0
    mov byte [esi + 0x17], 0
    mov word [esi + 0x20], 0
    mov word [esi + 0x22], 0
    mov word [esi + 0x24], 0
    mov byte [esi + 0x10], 0xe4
    mov byte [esi + 0x14], 0xe
    mov byte [esi + 0x15], 0x12
    xor ah, ah
    mov byte [esi + 0x12], 0x20
    add eax, strict dword 0x1bac
    mov word [esi + 0xe], ax
loc_573b6:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

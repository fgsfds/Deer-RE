bits 32
org 0x2d73c

%define PRINT_NOTICE 0x5130c
%define GAME_EXIT 0x14f28
%define SPAWN 0x15ee0
%define KRAND 0x46fa0
%define ROTATE_SPRITE 0x47f83
%define reset_weapons 0x2cfa4
%define reset_inventory 0x2d098

    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 4
    mov byte [ebp - 0x18], al
    mov esi, dword [0xbf560]
    sar esi, 0x10
    imul esi, esi, strict dword 0x623
    mov edx, 0xf
    xor eax, eax
    add esi, strict dword 0x8be10
    mov ecx, 0x80
    call 0x2f3c0
    mov word [esi + 0x284], 0
    mov edi, 0x1694e8
    mov dword [esi + 0x5dd], 0
    xor ebx, ebx
    mov dword [esi + 0x5fd], 0
    mov word [0x93c2], dx
    mov dword [esi + 0x601], 0
    mov word [0x93c4], bx
    mov word [esi + 0x5fb], 0
    mov word [0x93ca], bx
    mov word [esi + 0x607], 0
    xor eax, eax
    mov word [esi + 0x609], 0
    cmp ecx, 4
    jae short loc_2d7e2
    test cl, 1
    je short loc_2d7db
    stosb
loc_2d7db:
    shr ecx, 1
    db 0xf3, 0x66, 0xab    ; rep stosw with Watcom prefix order
    jmp short loc_2d80d
loc_2d7e2:
    test edi, 1
    je short loc_2d7ec
    stosb
    dec ecx
loc_2d7ec:
    test edi, 2
    je short loc_2d7f9
    stosw
    sub ecx, 2
loc_2d7f9:
    mov ebx, ecx
    shr ecx, 2
    rep stosd
    test bl, 2
    je short loc_2d807
    stosw
loc_2d807:
    test bl, 1
    je short loc_2d80d
    stosb
loc_2d80d:
    mov ecx, 0x400
    mov edi, 0x169568
    xor eax, eax
    cmp ecx, 4
    jae short loc_2d82b
    test cl, 1
    je short loc_2d824
    stosb
loc_2d824:
    shr ecx, 1
    db 0xf3, 0x66, 0xab    ; rep stosw with Watcom prefix order
    jmp short loc_2d856
loc_2d82b:
    test edi, 1
    je short loc_2d835
    stosb
    dec ecx
loc_2d835:
    test edi, 2
    je short loc_2d842
    stosw
    sub ecx, 2
loc_2d842:
    mov ebx, ecx
    shr ecx, 2
    rep stosd
    test bl, 2
    je short loc_2d850
    stosw
loc_2d850:
    test bl, 1
    je short loc_2d856
    stosb
loc_2d856:
    mov ecx, 0x200
    mov edi, 0x172e68
    xor eax, eax
    cmp ecx, 4
    jae short loc_2d874
    test cl, 1
    je short loc_2d86d
    stosb
loc_2d86d:
    shr ecx, 1
    db 0xf3, 0x66, 0xab    ; rep stosw with Watcom prefix order
    jmp short loc_2d89f
loc_2d874:
    test edi, 1
    je short loc_2d87e
    stosb
    dec ecx
loc_2d87e:
    test edi, 2
    je short loc_2d88b
    stosw
    sub ecx, 2
loc_2d88b:
    mov ebx, ecx
    shr ecx, 2
    rep stosd
    test bl, 2
    je short loc_2d899
    stosw
loc_2d899:
    test bl, 1
    je short loc_2d89f
    stosb
loc_2d89f:
    xor eax, eax
loc_2d8a1:
    movsx edx, ax
    xor bl, bl
    inc eax
    mov byte [edx + 0xc6850], bl
    cmp ax, strict word 0x400
    jl short loc_2d8a1
    xor eax, eax
    mov ebx, 0xffffffff
loc_2d8ba:
    movsx edx, ax
    inc eax
    mov word [nosplit edx*2 + 0xc5fb0], bx
    mov word [nosplit edx*2 + 0xc5f30], bx
    cmp ax, strict word 0x40
    jl short loc_2d8ba
    xor eax, eax
    mov ebx, 0xffffffff
loc_2d8db:
    movsx edx, ax
    inc eax
    mov word [nosplit edx*2 + 0xc67d0], bx
    mov word [nosplit edx*2 + 0xc66d0], bx
    mov word [nosplit edx*2 + 0xc6750], bx
    cmp ax, strict word 0x40
    jl short loc_2d8db
    xor edx, edx
    xor eax, eax
    xor edi, edi
    xor ebx, ebx
    mov dl, byte [ebp - 0x18]
    xor ecx, ecx
    call 0x2d284
    mov word [0xc5f28], di
    mov word [0xc5f2a], di
    mov word [0xc66c8], di
    mov word [0xc5f2e], di
    mov word [0xc5f2c], di
    mov word [0xc6c58], di
    mov word [0xbf53e], di
    mov word [0xbf53c], di
    mov word [0x93ca], di
    xor eax, eax
    xor edx, edx
    mov edi, 0xf
    mov dword [0xc3094], edx
    mov dword [0x93b8], edx
    mov dword [0x93bc], edx
    mov word [0x93c6], ax
    xor ebx, edx
    xor ecx, edx
    mov word [0x93c0], bx
    mov word [0x93c2], di
    mov word [0x93c8], cx
loc_2d988:
    movsx ebx, cx
    imul eax, ebx, 0x2c
    mov dl, byte [eax + 0x191379]
    cmp dl, 0x64
    jne short loc_2d9b6
    cmp word [0xcf65c], 1
    jle short loc_2d9ac
    mov eax, ebx
    call 0x40ecd
    jmp short loc_2d9e4
loc_2d9ac:
    xor dh, dh
    mov byte [eax + 0x191379], dh
    jmp short loc_2d9e4
loc_2d9b6:
    cmp dl, 0x65
    jne short loc_2d9e4
    xor edi, edi
    mov edx, 1
    mov word [eax + 0x191392], di
    mov word [eax + 0x191390], dx
    xor dl, dl
    mov byte [eax + 0x191379], dl
    mov edx, 0x76
    mov eax, ebx
    call 0x51390
loc_2d9e4:
    inc ecx
    cmp cx, 0x1000
    jl short loc_2d988
    xor bh, bh
    mov byte [0x21805c], bh
    xor bl, bl
    mov ecx, 0xffffffff
loc_2d9fb:
    movsx edx, bx
    imul eax, edx, 0x2c
    cmp word [eax + 0x191382], 0x400
    jge short loc_2da13
    mov eax, ecx
    call SPAWN
loc_2da13:
    inc ebx
    cmp bx, 0x1000
    jl short loc_2d9fb
    mov bx, word [0x217fcc]
    xor eax, eax
    xor edx, edx
    mov word [0xbf55c], ax
    test bx, bx
    jle short loc_2da7f
loc_2da31:
    movsx eax, dx
    mov ecx, 0x1be568
    shl eax, 5
    add ecx, eax
    cmp word [0xbf56e], 0x200
    jl short loc_2da53
    mov eax, 0x3450
    call GAME_EXIT
loc_2da53:
    mov eax, dword [0xbf56c]
    sar eax, 0x10
    imul eax, eax, 6
    xor edi, edi
    xor ebx, ebx
    mov dword [eax + 0x9b2b2], edi
    mov word [eax + 0x9b2b0], bx
    inc edx
    mov word [ecx + 0x1e], 0xffff
    cmp dx, word [0x217fcc]
    jl short loc_2da31
loc_2da7f:
    mov di, word [0xbf55c]
    xor ecx, ecx
    test di, di
    jle short loc_2dae0
    mov edi, 0x441
loc_2da92:
    movsx eax, cx
    mov eax, dword [nosplit eax*2 + 0x20036]
    sar eax, 0x10
    imul eax, eax, 0x28
    mov dx, word [eax + 0x20a068]
    mov bx, word [eax + 0x20a06a]
    add ebx, edx
    mov eax, edx
    cmp dx, bx
    jge short loc_2dad3
loc_2dab9:
    movsx edx, ax
    shl edx, 5
    mov word [edx + 0x1be578], di
    inc eax
    mov word [edx + 0x1be57a], di
    cmp ax, bx
    jl short loc_2dab9
loc_2dad3:
    mov dx, word [0xbf55c]
    inc ecx
    cmp cx, dx
    jl short loc_2da92
loc_2dae0:
    cmp word [0xbf53e], 0
    jne short loc_2db0c
    mov eax, dword [0xbffb3]
    sar eax, 2
    mov edx, 0x209d68
    and eax, strict dword 0xff
    call 0x4aa2a
    mov eax, dword [esi + 0x268]
    mov dword [0x215c9c], eax
loc_2db0c:
    xor eax, eax
    mov word [0x1816e8], ax
    mov word [0x17cee8], ax
    call 0x52ba8
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    lea eax, [byte eax + 0]

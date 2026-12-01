bits 32
org 0x24bcc

%define set_interpolation 0x23da4
%define stop_interpolation 0x23df8
%define ceiling_space 0x23f28
%define floor_space 0x23f74

%define SET_SPRITE 0x40b6d
%define CHANGE_SPRITE_SECT 0x410f9
%define CLIP_MOVE 0x430f3
%define GET_FLOOR_Z_OF_SLOPE 0x4decc
%define GET_INC_ANGLE 0x19ff0
%define MAKE_IT_FALL 0x1a340
%define PRINT_NOTICE 0x5130c
%define EXECUTE_ACTOR_SCRIPT 0x23b2c
%define EGS 0x15c74
%define SPAWN 0x15ee0
%define BADGUY 0x14814
%define KRAND 0x46fa0
%define DELETE_SPRITE 0x40ecd
%define GET_ANGLE 0x3b4fc

%define move_sprite 0x24024
%define ssp 0x24400
%define spawn_money 0x2451c
%define spawn_mail 0x2459c
%define spawn_paper 0x2461c

move_cyclers:
    push ebp
    mov ebp, esp
    mov esp, ebp
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    mov ebx, eax
    mov ax, word [0x216f96]
    test ax, ax
    jl short loc_24c1b
loc_24be7:
    movsx edx, ax
    imul edx, edx, 0x2c
    mov cx, word [edx + 0x191376]
    cmp cx, 0x5a1
    je short loc_24c20
    cmp cx, 0x5a2
    jne short loc_24c0b
    cmp bx, word [edx + 0x191380]
    je short loc_24c20
loc_24c0b:
    movsx edx, ax
    mov ax, word [nosplit edx*2 + 0x18cf68]
    test ax, ax
    jge short loc_24be7
loc_24c1b:
    mov eax, 0xffffffff
loc_24c20:
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    times 8 db 0    ; Object alignment
    push ebp
    mov ebp, esp
    mov eax, 0x2950
    call PRINT_NOTICE
    xor eax, eax
    mov esp, ebp
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    mov eax, 0x2970
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    lea eax, [byte eax + 0]

move_dummy_players:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0xc
    mov ax, word [0x216fa6]
    test ax, ax
    jl near loc_24e1b
loc_24c72:
    movsx esi, ax
    imul ebx, esi, 0x2c
    mov dx, word [nosplit esi*2 + 0x18cf68]
    mov dword [ebp - 0x18], edx
    mov edx, dword [ebx + 0x191384]
    sar edx, 0x10
    imul edx, edx, 0x2c
    mov dx, word [edx + 0x19138a]
    mov word [ebp - 0x1c], dx
    mov edx, dword [ebp - 0x1e]
    sar edx, 0x10
    imul edx, edx, strict dword 0x623
    mov ecx, dword [edx + 0x8c0a8]
    sar ecx, 0x10
    imul ecx, ecx, 0x28
    mov di, word [ecx + 0x20a08a]
    mov dword [ebp - 0x20], ecx
    cmp di, 1
    jne short loc_24cd8
    mov ecx, dword [edx + 0x8c106]
    sar ecx, 0x10
    imul ecx, ecx, 0x2c
    cmp word [ecx + 0x191392], 0
    jg short loc_24cfb
loc_24cd8:
    mov edx, dword [ebp - 0x1e]
    sar edx, 0x10
    imul edx, edx, strict dword 0x623
    mov ebx, 0xffffffff
    cwde
    mov word [edx + 0x8c116], bx
    call DELETE_SPRITE
    jmp near loc_24e0f
loc_24cfb:
    cmp byte [edx + 0x8c352], 0
    je near loc_24d79
    cmp byte [edx + 0x8c34d], 1
    jne short loc_24d79
    mov ecx, dword [ebp - 0x20]
    cmp word [ecx + 0x20a08a], 1
    jne short loc_24d79
    mov ecx, dword [ebx + 0x19137e]
    sar ecx, 0x10
    imul ecx, ecx, 0x28
    mov dx, word [edx + 0x8c0a4]
    mov word [ebx + 0x191384], dx
    imul edx, esi, 0x47
    mov edi, 0x101
    mov ecx, dword [ecx + 0x20a06c]
    mov word [ebx + 0x191374], di
    add ecx, strict dword 0x1b00
    mov dword [ebx + 0x191370], ecx
    mov ebx, dword [edx + 0x20467]
    cmp ebx, 8
    jne short loc_24d6e
    xor esi, esi
    mov dword [edx + 0x20467], esi
    jmp short loc_24db0
loc_24d6e:
    lea ecx, [ebx + 1]
    mov dword [edx + 0x20467], ecx
    jmp short loc_24db0
loc_24d79:
    movsx ebx, ax
    imul ebx, ebx, 0x2c
    mov edx, dword [ebx + 0x19137e]
    sar edx, 0x10
    imul edx, edx, 0x28
    cmp word [edx + 0x20a08a], 2
    je short loc_24da1
    mov edx, dword [edx + 0x20a070]
    mov dword [ebx + 0x191370], edx
loc_24da1:
    movsx edx, ax
    imul edx, edx, 0x2c
    mov word [edx + 0x191374], 0x8000
loc_24db0:
    mov edx, dword [ebp - 0x1e]
    sar edx, 0x10
    imul edx, edx, strict dword 0x623
    movsx esi, ax
    imul eax, esi, 0x2c
    mov ebx, dword [edx + 0x8c024]
    mov edi, dword [edx + 0x8c048]
    mov ecx, dword [eax + 0x191368]
    sub ebx, edi
    mov edi, dword [edx + 0x8c04c]
    add ecx, ebx
    mov ebx, dword [edx + 0x8c028]
    mov edx, dword [eax + 0x19136c]
    sub ebx, edi
    mov dword [eax + 0x191368], ecx
    add edx, ebx
    mov ecx, dword [eax + 0x191370]
    mov dword [eax + 0x19136c], edx
    mov ebx, edx
    mov edx, dword [eax + 0x191368]
    mov eax, esi
    call SET_SPRITE
loc_24e0f:
    mov eax, dword [ebp - 0x18]
    test ax, ax
    jge near loc_24c72
loc_24e1b:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    lea eax, [byte eax + 0]

move_players:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0xc
    mov di, word [0x216fa0]
    test di, di
    jl near loc_251ba
loc_24e43:
    movsx eax, di
    imul esi, eax, 0x2c
    mov dx, word [nosplit eax*2 + 0x18cf68]
    add esi, strict dword 0x191368
    mov dword [ebp - 0x18], edx
    mov edx, dword [esi + 0x20]
    sar edx, 0x10
    mov dword [ebp - 0x20], edx
    imul ecx, edx, strict dword 0x623
    imul edx, eax, 0x47
    mov bx, word [esi + 0x1e]
    add ecx, strict dword 0x8be10
    test bx, bx
    jl near loc_25086
    cmp word [ecx + 0x2d4], 0
    jl short loc_24ec5
    mov ebx, dword [ecx + 0x238]
    mov dword [esi], ebx
    mov ebx, dword [ecx + 0x23c]
    mov dword [esi + 4], ebx
    mov ebx, dword [ecx + 0x240]
    add ebx, strict dword 0x2800
    mov dword [esi + 8], ebx
    mov dword [edx + 0x20463], ebx
    mov dx, word [ecx + 0x296]
    mov word [esi + 0x1c], dx
    mov ebx, dword [esi + 4]
    mov ecx, dword [esi + 8]
    jmp near loc_25175
loc_24ec5:
    cmp dword [0xbffe3], 1
    jle short loc_24ee1
    lea edx, [ebp - 0x1c]
    mov eax, dword [ebp - 0x20]
    call 0x28d9c
    mov word [0xc3398], ax
    jmp short loc_24ef0
loc_24ee1:
    mov ax, word [esi + 0x22]
    xor ebx, ebx
    mov word [0xc3398], ax
    mov dword [ebp - 0x1c], ebx
loc_24ef0:
    mov ebx, dword [ebp - 0x1c]
    mov edx, dword [esi + 0x20]
    movsx eax, di
    sar edx, 0x10
    call EXECUTE_ACTOR_SCRIPT
    cmp dword [0xbffe3], 1
    jle short loc_24f70
    mov eax, dword [0xc3396]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, dword [eax + 0x8c106]
    sar edx, 0x10
    imul edx, edx, 0x2c
    cmp word [edx + 0x191392], 0
    jle short loc_24f70
    cmp byte [esi + 0x15], 0x20
    jbe short loc_24f70
    cmp byte [edx + 0x19137d], 0x20
    jae short loc_24f70
    cmp dword [ebp - 0x1c], strict dword 0x578
    jge short loc_24f70
    cmp word [ecx + 0x2e0], 0
    jne short loc_24f70
    mov word [ecx + 0x2e0], 1
    mov word [ecx + 0x52a], 0xffff
    mov ax, word [eax + 0x8c108]
    mov word [ecx + 0x30e], ax
loc_24f70:
    cmp byte [0xbf570], 0
    je short loc_24f89
    mov ax, word [0xbf378]
    mov word [esi + 0xc], 0x101
    mov word [esi + 0x2a], ax
loc_24f89:
    cmp word [esi + 0x2a], 0
    jle short loc_24fd9
    movsx eax, di
    imul eax, eax, 0x47
    mov dl, byte [0xbf570]
    mov word [eax + 0x2043f], di
    test dl, dl
    jne near loc_25076
    mov eax, dword [esi + 0x16]
    sar eax, 0x10
    call ceiling_space
    test eax, eax
    jne short loc_24fcd
    mov eax, dword [esi + 0x16]
    sar eax, 0x10
    call floor_space
    test eax, eax
    je near loc_25076
loc_24fcd:
    mov eax, ecx
    call 0x29578
    jmp near loc_25076
loc_24fd9:
    mov eax, dword [esi]
    mov dword [ecx + 0x214], eax
    mov eax, dword [esi + 4]
    mov dword [ecx + 0x218], eax
    mov eax, dword [esi + 8]
    mov word [ecx + 0x2d4], 0xffff
    sub eax, strict dword 0x1400
    mov di, word [ecx + 0x2c2]
    mov dword [ecx + 0x21c], eax
    test di, di
    jl short loc_25076
    mov edx, dword [ecx + 0x2c0]
    sar edx, 0x10
    imul edx, edx, 0x2c
    cmp word [edx + 0x191382], 0x400
    jge short loc_25076
    mov eax, dword [edx + 0x19136c]
    sub eax, dword [ecx + 0x218]
    mov edi, dword [ecx + 0x214]
    mov ebx, eax
    mov eax, dword [edx + 0x191368]
    mov edx, ebx
    sub eax, edi
    call GET_ANGLE
    movsx edx, ax
    mov eax, dword [ecx + 0x292]
    sar eax, 0x10
    call GET_INC_ANGLE
    cwde
    mov edx, eax
    mov eax, dword [ecx + 0x292]
    sar edx, 1
    sar eax, 0x10
    add eax, edx
    mov word [ecx + 0x294], ax
    and byte [ecx + 0x295], 7
loc_25076:
    mov ax, word [ecx + 0x294]
    mov word [esi + 0x1c], ax
    jmp near loc_2517c
loc_25086:
    mov ebx, dword [ecx + 0x524]
    sar ebx, 0x10
    cmp ebx, -1
    jne short loc_2509e
    call DELETE_SPRITE
    jmp near loc_251ae
loc_2509e:
    mov eax, dword [esi]
    mov dword [edx + 0x2045b], eax
    mov eax, dword [esi + 4]
    mov dword [edx + 0x2045f], eax
    mov eax, dword [esi + 8]
    mov dword [edx + 0x20463], eax
    mov ah, byte [esi + 0x14]
    mov word [esi + 0xc], 0
    cmp ah, 0x2a
    jae short loc_250d4
    mov dl, ah
    add dl, 4
    mov byte [esi + 0x14], dl
    or byte [esi + 0xc], 2
    jmp short loc_250d8
loc_250d4:
    mov byte [esi + 0x14], 0x2a
loc_250d8:
    mov bl, byte [esi + 0x15]
    cmp bl, 0x24
    jae short loc_250ea
    mov bh, bl
    add bh, 4
    mov byte [esi + 0x15], bh
    jmp short loc_2512a
loc_250ea:
    mov eax, dword [esi + 0x16]
    sar eax, 0x10
    imul eax, eax, 0x28
    mov byte [esi + 0x15], 0x24
    cmp word [eax + 0x20a08a], 2
    je short loc_25109
    movsx eax, di
    call MAKE_IT_FALL
loc_25109:
    cmp word [esi + 0x24], 0
    jne short loc_2512a
    mov eax, dword [esi + 0x16]
    sar eax, 0x10
    imul eax, eax, 0x28
    cmp word [eax + 0x20a08a], 1
    jne short loc_2512a
    add dword [esi + 8], strict dword 0x2000
loc_2512a:
    cmp word [esi + 0x2a], 8
    jge short loc_2515a
    mov word [esi + 0x20], 0x80
    mov edx, 0x10001
    mov ax, word [ecx + 0x294]
    mov cx, word [esi + 0x2a]
    mov word [esi + 0x1c], ax
    inc ecx
    movsx eax, di
    mov word [esi + 0x2a], cx
    call ssp
    jmp short loc_2517c
loc_2515a:
    mov edx, 0x7ff
    mov ax, word [ecx + 0x294]
    mov ebx, dword [esi + 4]
    sub edx, eax
    mov ecx, dword [esi + 8]
    mov word [esi + 0x1c], dx
    movsx eax, di
loc_25175:
    mov edx, dword [esi]
    call SET_SPRITE
loc_2517c:
    mov eax, dword [esi + 0x16]
    sar eax, 0x10
    imul eax, eax, 0x28
    test byte [eax + 0x20a074], 1
    je short loc_25196
    mov edx, dword [eax + 0x20a079]
    jmp short loc_2519c
loc_25196:
    mov edx, dword [eax + 0x20a081]
loc_2519c:
    mov eax, dword [esi + 0xd]
    sar edx, 0x18
    sar eax, 0x18
    sub edx, eax
    sar edx, 1
    add eax, edx
    mov byte [esi + 0x10], al
loc_251ae:
    mov edi, dword [ebp - 0x18]
    test di, di
    jge near loc_24e43
loc_251ba:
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
    mov eax, 0x298c
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    lea eax, [byte eax + 0]

move_fallers:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0xc
    mov ax, word [0x216fa4]
    mov word [ebp - 0x18], ax
    test ax, ax
    jl near loc_25502
loc_251f6:
    mov eax, dword [ebp - 0x1a]
    sar eax, 0x10
    imul esi, eax, 0x2c
    mov dx, word [nosplit eax*2 + 0x18cf68]
    mov dword [ebp - 0x20], edx
    imul edx, eax, 0x47
    add esi, strict dword 0x191368
    mov ecx, dword [edx + 0x20467]
    mov bx, word [esi + 0x18]
    test ecx, ecx
    jne near loc_2533e
    sub dword [esi + 8], strict dword 0x1000
    mov ebx, dword [esi + 0x1a]
    sar ebx, 0x10
    mov dword [edx + 0x2046b], ebx
    mov edi, dword [esi + 0x28]
    call 0x24c30
    sar edi, 0x10
    test ax, ax
    jl near loc_25319
    cmp ax, strict word 0x6ee
    je short loc_2526e
    cmp ax, strict word 0x6f5
    je short loc_2526e
    cmp ax, strict word 0x592
    je short loc_2526e
    cmp ax, strict word 0x52c
    je short loc_2526e
    cmp ax, strict word 0x4f9
    jne near loc_2530c
loc_2526e:
    cmp word [esi + 0x2a], 0
    jg near loc_25319
    mov eax, dword [ebp - 0x1a]
    sar eax, 0x10
    imul eax, eax, 0x47
    mov ecx, 1
    mov dx, word [0x216fa4]
    mov dword [eax + 0x20467], ecx
    test dx, dx
    jl near loc_25319
loc_2529d:
    movsx edi, dx
    imul eax, edi, 0x2c
    mov ebx, dword [ebp - 0x1a]
    sar ebx, 0x10
    imul ebx, ebx, 0x2c
    mov cx, word [eax + 0x191390]
    cmp cx, word [ebx + 0x191390]
    jne short loc_252fa
    imul edi, edi, 0x47
    mov dword [edi + 0x20467], 1
    mov bl, byte [eax + 0x191374]
    and bl, 0xbf
    mov di, word [eax + 0x191376]
    mov byte [eax + 0x191374], bl
    cmp di, 0x534
    je short loc_252ed
    cmp di, 0x52f
    jne short loc_252fa
loc_252ed:
    movsx eax, dx
    imul eax, eax, 0x2c
    or byte [eax + 0x191375], 0x80
loc_252fa:
    movsx edx, dx
    mov dx, word [nosplit edx*2 + 0x18cf68]
    test dx, dx
    jge short loc_2529d
    jmp short loc_25319
loc_2530c:
    xor ebx, ebx
    mov word [edx + 0x2043d], bx
    mov word [esi + 0x2a], di
loc_25319:
    mov eax, dword [ebp - 0x1a]
    sar eax, 0x10
    imul eax, eax, 0x47
    mov ecx, dword [esi + 8]
    mov ax, word [eax + 0x2046b]
    add ecx, strict dword 0x1000
    mov word [esi + 0x1c], ax
    mov dword [esi + 8], ecx
    jmp near loc_254f2
loc_2533e:
    cmp ecx, 1
    jne near loc_254f2
    mov cx, word [esi + 0x26]
    test cx, cx
    jle short loc_25387
    mov eax, ecx
    sub eax, 3
    mov word [esi + 0x26], ax
    call KRAND
    add eax, strict dword 0x40
    xor ah, ah
    and al, 0x7f
    mov word [esi + 0x20], ax
    call KRAND
    and ah, 3
    add ah, 4
    mov edx, eax
    mov word [esi + 0x24], ax
    neg edx
    mov word [esi + 0x24], dx
    jmp near loc_254f2
loc_25387:
    mov di, word [esi + 0x20]
    test di, di
    jle short loc_253a3
    mov edx, edi
    sub edx, 2
    mov word [esi + 0x20], dx
    mov edx, 0x10001
    call ssp
loc_253a3:
    mov eax, dword [esi + 0x16]
    sar eax, 0x10
    call floor_space
    test eax, eax
    je short loc_253b6
    xor edi, edi
    jmp short loc_253e0
loc_253b6:
    mov eax, dword [esi + 0x16]
    sar eax, 0x10
    call ceiling_space
    test eax, eax
    je short loc_253da
    mov eax, dword [0xbf330]
    mov edx, eax
    mov ecx, 6
    sar edx, 0x1f
    idiv ecx
    mov edi, eax
    jmp short loc_253e0
loc_253da:
    mov edi, dword [0xbf330]
loc_253e0:
    movsx eax, bx
    imul eax, eax, 0x28
    mov eax, dword [eax + 0x20a070]
    mov edx, dword [esi + 8]
    sub eax, strict dword 0x100
    cmp eax, edx
    jle short loc_2541d
    mov cx, word [esi + 0x24]
    add ecx, edi
    mov word [esi + 0x24], cx
    cmp cx, 0x1800
    jle short loc_2540f
    mov word [esi + 0x24], 0x1800
loc_2540f:
    mov eax, dword [esi + 0x22]
    mov ecx, dword [esi + 8]
    sar eax, 0x10
    add ecx, eax
    mov dword [esi + 8], ecx
loc_2541d:
    movsx eax, bx
    imul eax, eax, 0x28
    mov edi, dword [esi + 8]
    mov eax, dword [eax + 0x20a070]
    sub eax, edi
    cmp eax, strict dword 0x1000
    jge near loc_254f2
    call KRAND
    xor ah, ah
    and al, 7
    inc eax
    xor edi, edi
    mov word [ebp - 0x1c], ax
    jmp near loc_254d9
loc_2544e:
    mov eax, dword [ebp - 0x1a]
    push byte 5
    sar eax, 0x10
    push eax
    mov edx, 0xfffffe00
    call KRAND
    and eax, strict dword 0x7ff
    sub edx, eax
    push edx
    call KRAND
    xor ah, ah
    and al, 0x3f
    add eax, strict dword 0x40
    cwde
    push eax
    call KRAND
    and ah, 7
    cwde
    push eax
    push byte 0x10
    push byte 0x10
    push byte -8
    call KRAND
    xor ah, ah
    and al, 0xf
    add eax, strict dword 0x63b
    cwde
    mov ecx, dword [esi + 8]
    push eax
    sub ecx, strict dword 0x800
    call KRAND
    and eax, strict dword 0x1fff
    sub ecx, eax
    call KRAND
    and eax, strict dword 0xff
    add eax, dword [esi + 4]
    lea ebx, [eax - 0x80]
    call KRAND
    and eax, strict dword 0xff
    add eax, dword [esi]
    lea edx, [eax - 0x80]
    mov eax, dword [esi + 0x16]
    sar eax, 0x10
    inc edi
    call EGS
loc_254d9:
    mov eax, dword [ebp - 0x1e]
    sar eax, 0x10
    cmp edi, eax
    jl near loc_2544e
    mov eax, dword [ebp - 0x1a]
    sar eax, 0x10
    call DELETE_SPRITE
loc_254f2:
    mov eax, dword [ebp - 0x20]
    mov word [ebp - 0x18], ax
    test ax, ax
    jge near loc_251f6
loc_25502:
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
    mov eax, 0x29a4
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    times 3 db 0    ; Object alignment

empty_entry_before_move_weapons:
    push ebp
    mov ebp, esp
    mov esp, ebp
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    mov esp, ebp
    pop ebp
    ret
    nop

move_transports:
    push ebp
    mov ebp, esp
    mov eax, 0x29c4
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    times 15 db 0    ; Object alignment

move_actors:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 4
    mov eax, dword [0xbf560]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov dx, word [eax + 0x8c419]
    test dx, dx
    jle short loc_255b4
    mov ebx, edx
    dec bx
    mov word [eax + 0x8c419], bx
    jne short loc_255b4
    mov byte [eax + 0x8c34c], 8
    mov byte [0xbf573], 1
    mov edx, dword [0xbffeb]
    inc edx
    mov dword [0xbffeb], edx
    cmp edx, 6
    jle short loc_255aa
    xor ecx, ecx
    mov dword [0xbffeb], ecx
loc_255aa:
    mov eax, dword [0xbffeb]
    mov dword [0xbffdb], eax
loc_255b4:
    mov cx, word [0x216f8e]
    test cx, cx
    jl near loc_2566e
loc_255c4:
    movsx eax, cx
    imul ebx, eax, 0x2c
    add ebx, strict dword 0x191368
    mov di, word [nosplit eax*2 + 0x18cf68]
    mov dl, byte [ebx + 0x14]
    mov si, word [ebx + 0x18]
    test dl, dl
    je short loc_255ef
    test si, si
    jl short loc_255ef
    cmp si, 0x400
    jl short loc_255f9
loc_255ef:
    movsx eax, cx
    call DELETE_SPRITE
    jmp short loc_25663
loc_255f9:
    imul eax, eax, 0x47
    mov edx, dword [ebx]
    mov dword [eax + 0x2045b], edx
    mov edx, dword [ebx + 4]
    mov dword [eax + 0x2045f], edx
    mov edx, dword [ebx + 8]
    mov esi, dword [0xbffe3]
    mov dword [eax + 0x20463], edx
    cmp esi, 2
    jge short loc_2564b
    mov eax, ebx
    call BADGUY
    test ax, ax
    je short loc_2564b
    mov dh, byte [0x9689]
    cmp dh, 1
    jne short loc_25640
    mov word [ebx + 0xc], 0x8000
    jmp short loc_25663
loc_25640:
    cmp dh, 2
    jne short loc_2564b
    mov word [ebx + 0xc], 0x101
loc_2564b:
    lea edx, [ebp - 0x18]
    mov eax, ebx
    call 0x28c68
    mov ebx, dword [ebp - 0x18]
    movsx edx, ax
    movsx eax, cx
    call EXECUTE_ACTOR_SCRIPT
loc_25663:
    mov ecx, edi
    test di, di
    jge near loc_255c4
loc_2566e:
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
    mov eax, 0x29e4
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    lea eax, [byte eax + 0]
    push ebp
    mov ebp, esp
    mov eax, 0x2a00
    call PRINT_NOTICE
    xor eax, eax
    mov esp, ebp
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    mov eax, 0x2a24
    call PRINT_NOTICE
    xor eax, eax
    mov esp, ebp
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    mov eax, 0x2a44
    call PRINT_NOTICE
    xor eax, eax
    mov esp, ebp
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    mov eax, 0x2a60
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    lea eax, [byte eax + 0]
    push ebp
    mov ebp, esp
    mov eax, 0x2a7c
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    times 3 db 0    ; Object alignment

move_explosions:
    push ebp
    mov ebp, esp
    mov eax, 0x2a9c
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    times 15 db 0    ; Object alignment

move_effectors:
    push ebp
    mov ebp, esp
    mov eax, 0x2abc
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    times 15 db 0    ; Object alignment

dummy_func:
    push ebp
    mov ebp, esp
    mov eax, 0x2adc
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    lea eax, [byte eax + 0]

ten_text:
    push ebp
    mov ebp, esp
    mov eax, 0x2af8
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    lea eax, [byte eax + 0]
    push ebp
    mov ebp, esp
    push ebx
    push edx
    mov dx, word [0x9988]
    movsx ebx, ax
    mov dword [0xbd714], ebx
    cmp ax, strict word 0x3e8
    jl short loc_25779
    cmp ax, strict word 0x3f1
    jle short loc_257ba
loc_25779:
    test ax, ax
    jne short loc_25787
    mov dx, word [0xc45b8]
    jmp short loc_257b1
loc_25787:
    cmp ax, strict word 0x32
    jne short loc_25796
    mov dx, word [0xc45bc]
    jmp short loc_257b1
loc_25796:
    cmp ax, strict word 0x12c
    jl short loc_257ab
    cmp ax, strict word 0x190
    jge short loc_257ab
    mov dx, word [0x998e]
    jmp short loc_257b1
loc_257ab:
    cmp ax, strict word 0x6e
    xor edx, edx
loc_257b1:
    mov word [0x998a], 0xffff
loc_257ba:
    mov word [0x9988], dx
    lea esp, [ebp - 8]
    pop edx
    pop ebx
    pop ebp
    ret

save_temp:
    push ebp
    mov ebp, esp
    mov eax, 0x2b10
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    lea eax, [byte eax + 0]

get_angle_players:
    push ebp
    mov ebp, esp
    mov eax, 0x2b28
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    lea eax, [byte eax + 0]

load_player_header:
    push ebp
    mov ebp, esp
    mov eax, 0x2b48
    call PRINT_NOTICE
    xor eax, eax
    mov esp, ebp
    pop ebp
    ret 4
    lea eax, [byte eax + 0]

load_player:
    push ebp
    mov ebp, esp
    mov eax, 0x2b64
    call PRINT_NOTICE
    xor eax, eax
    mov esp, ebp
    pop ebp
    ret
    nop

save_player:
    push ebp
    mov ebp, esp
    mov eax, 0x2b80
    call PRINT_NOTICE
    xor eax, eax
    mov esp, ebp
    pop ebp
    ret
    nop
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    cmp byte [0x21ebd1], 0
    je short loc_2584d
    mov ecx, 1
    xor eax, eax
    mov dword [0x9994], ecx
    jmp short loc_2586c
loc_2584d:
    cmp dword [0x9994], 0
    je short loc_2586a
    xor ebx, ebx
    mov eax, 1
    mov dword [0x9994], ebx
    lea esp, [ebp - 8]
    pop ecx
    pop ebx
    pop ebp
    ret
loc_2586a:
    xor eax, eax
loc_2586c:
    lea esp, [ebp - 8]
    pop ecx
    pop ebx
    pop ebp
    ret
    nop

bits 32
org 0x27a60

%define ROTATE_SPRITE 0x47f83
%define DRAW_LINE_256 0x451d7

draw_overhead_map:
    push ebp
    mov ebp, esp
    push esi
    push edi
    sub esp, strict dword 0x118
    mov dword [ebp - 0x118], eax
    mov dword [ebp - 0x114], edx
    mov dword [ebp - 0x110], ebx
    mov word [ebp - 0x18], cx
    mov eax, dword [ebp - 0x1a]
    sar eax, 0x10
    mov edx, eax
    neg edx
    and edx, strict dword 0x7ff
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    sar edx, 0x10
    imul ebx, edx
    mov edx, 0x600
    sub edx, eax
    mov eax, edx
    and eax, strict dword 0x7ff
    mov eax, dword [nosplit eax*2 + 0x1bd566]
    mov edx, dword [ebp - 0x110]
    sar eax, 0x10
    imul edx, eax
    mov dword [ebp - 0xfc], edx
    mov eax, ebx
    mov edx, dword [0x216f6c]
    imul edx
    shrd eax, edx, 0x10
    mov edx, dword [0x216f6c]
    mov dword [ebp - 0x100], eax
    mov eax, dword [ebp - 0xfc]
    mov dword [ebp - 0xf8], ebx
    imul edx
    shrd eax, edx, 0x10
    xor edx, edx
    mov dword [ebp - 0x104], eax
    mov dword [ebp - 0x94], edx
    mov dword [ebp - 0x5c], edx
    jmp near loc_27dd4
loc_27b07:
    mov eax, ecx
    xor edx, edx
    sar eax, 3
    and ecx, 7
    mov dl, byte [eax + 0x1694e8]
    mov eax, 1
    shl eax, cl
    test edx, eax
    je near loc_27dbe
    mov eax, dword [ebp - 0x5c]
    mov edx, dword [ebp - 0x5c]
    mov eax, dword [eax + 0x20a066]
    mov edx, dword [edx + 0x20a068]
    sar eax, 0x10
    sar edx, 0x10
    lea ebx, [eax + edx]
    mov edx, dword [ebp - 0x5c]
    mov edx, dword [edx + 0x20a06c]
    mov dword [ebp - 0xe8], edx
    mov edx, dword [ebp - 0x5c]
    mov edx, dword [edx + 0x20a070]
    mov dword [ebp - 0xf0], ebx
    mov dword [ebp - 0xec], edx
    mov edx, eax
    mov ebx, 0x1be568
    shl edx, 5
    mov dword [ebp - 0x98], eax
    add ebx, edx
    mov edx, dword [ebp - 0xf0]
    mov dword [ebp - 0x108], ebx
    cmp eax, edx
    jge near loc_27dbe
loc_27b8b:
    mov edx, dword [ebp - 0x108]
    mov edx, dword [edx + 8]
    sar edx, 0x10
    test edx, edx
    jl near loc_27d94
    mov eax, dword [ebp - 0x108]
    mov eax, dword [eax + 0xa]
    sar eax, 0x10
    imul eax, eax, 0x28
    mov edi, dword [ebp - 0xe8]
    cmp edi, dword [eax + 0x20a06c]
    jne short loc_27bec
    mov ebx, dword [ebp - 0xec]
    cmp ebx, dword [eax + 0x20a070]
    jne short loc_27bec
    shl edx, 5
    mov eax, dword [ebp - 0x108]
    mov edx, dword [edx + 0x1be574]
    mov eax, dword [eax + 0xc]
    sar edx, 0x10
    sar eax, 0x10
    or eax, edx
    test al, 0x30
    je near loc_27d94
loc_27bec:
    mov eax, dword [ebp - 0x108]
    mov eax, dword [eax + 8]
    sar eax, 0x10
    mov edx, dword [ebp - 0x108]
    shl eax, 5
    mov edx, dword [edx + 0xc]
    mov eax, dword [eax + 0x1be574]
    sar edx, 0x10
    sar eax, 0x10
    or eax, edx
    test al, 1
    mov eax, dword [ebp - 0x108]
    mov eax, dword [eax + 0xa]
    sar eax, 0x10
    sar eax, 3
    xor edx, edx
    mov dl, byte [eax + 0x1694e8]
    mov eax, dword [ebp - 0x108]
    mov ax, word [eax + 0xc]
    xor ah, ah
    and al, 7
    movsx ecx, ax
    mov eax, 1
    shl eax, cl
    test edx, eax
    jne near loc_27d94
    mov ecx, dword [ebp - 0x108]
    mov esi, dword [ebp - 0x118]
    mov eax, dword [ebp - 0x108]
    mov edi, dword [ebp - 0x114]
    mov edx, dword [ebp - 0xf8]
    mov ecx, dword [ecx]
    mov eax, dword [eax + 4]
    sub ecx, esi
    sub eax, edi
    mov edi, dword [ebp - 0xfc]
    mov esi, eax
    mov dword [ebp - 0xc0], eax
    neg esi
    mov eax, ecx
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [0x216f88]
    mov edi, dword [ebp - 0x104]
    shl edx, 0xb
    mov esi, ecx
    add eax, edx
    mov edx, dword [ebp - 0x100]
    mov dword [ebp - 0xa0], eax
    mov eax, dword [ebp - 0xc0]
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [0x216f84]
    shl edx, 0xb
    add eax, edx
    mov dword [ebp - 0xa4], eax
    mov eax, dword [ebp - 0x108]
    mov eax, dword [eax + 6]
    sar eax, 0x10
    shl eax, 5
    mov ebx, dword [ebp - 0x114]
    add eax, strict dword 0x1be568
    mov edi, dword [ebp - 0xfc]
    mov edx, dword [ebp - 0x118]
    mov ecx, dword [eax]
    mov eax, dword [eax + 4]
    sub ecx, edx
    sub eax, ebx
    mov edx, dword [ebp - 0xf8]
    mov esi, eax
    mov dword [ebp - 0xc0], eax
    neg esi
    mov eax, ecx
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [0x216f88]
    mov edi, dword [ebp - 0x104]
    shl edx, 0xb
    mov esi, ecx
    add eax, edx
    mov edx, dword [ebp - 0x100]
    mov dword [ebp - 0xa8], eax
    mov eax, dword [ebp - 0xc0]
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [0x216f84]
    push byte 0x18
    shl edx, 0xb
    mov ebx, dword [ebp - 0xa8]
    add eax, edx
    mov edx, dword [ebp - 0xa4]
    mov dword [ebp - 0xac], eax
    mov ecx, eax
    mov eax, dword [ebp - 0xa0]
    call DRAW_LINE_256
loc_27d94:
    mov ebx, dword [ebp - 0x98]
    mov ecx, dword [ebp - 0x108]
    mov esi, dword [ebp - 0xf0]
    inc ebx
    add ecx, 0x20
    mov dword [ebp - 0x98], ebx
    mov dword [ebp - 0x108], ecx
    cmp ebx, esi
    jl near loc_27b8b
loc_27dbe:
    mov ecx, dword [ebp - 0x5c]
    mov esi, dword [ebp - 0x94]
    add ecx, 0x28
    inc esi
    mov dword [ebp - 0x5c], ecx
    mov dword [ebp - 0x94], esi
loc_27dd4:
    mov eax, dword [0x217fcc]
    mov ecx, dword [ebp - 0x94]
    sar eax, 0x10
    cmp eax, ecx
    jg near loc_27b07
    mov eax, dword [0xbf560]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    xor esi, esi
    mov eax, dword [eax + 0x8c106]
    mov dword [ebp - 0x1c], esi
    sar eax, 0x10
    mov dword [ebp - 0x58], esi
    mov dword [ebp - 0x9c], eax
    jmp near loc_283a4
loc_27e14:
    mov eax, edi
    mov ecx, edi
    xor edx, edx
    sar eax, 3
    and ecx, 7
    mov dl, byte [eax + 0x1694e8]
    mov eax, 1
    shl eax, cl
    test edx, eax
    je near loc_28394
    mov eax, dword [ebp - 0x58]
    mov eax, dword [eax + 0x21778c]
    sar eax, 0x10
    mov dword [ebp - 0x24], eax
    test eax, eax
    jl near loc_28394
loc_27e4c:
    mov esi, dword [ebp - 0x24]
    imul ecx, esi, 0x2c
    mov edi, dword [ebp - 0x9c]
    add ecx, strict dword 0x191368
    cmp esi, edi
    je near loc_2837c
    mov eax, dword [ecx + 0xa]
    sar eax, 0x10
    test ah, 0x80
    jne near loc_2837c
    cmp word [ecx + 0xc], 0x101
    je near loc_2837c
    cmp byte [ecx + 0x14], 0
    je near loc_2837c
    mov byte [ebp - 0xc], 0x47
    test byte [ecx + 0xc], 1
    je short loc_27e99
    mov byte [ebp - 0xc], 0xea
loc_27e99:
    mov eax, dword [ecx]
    mov dword [ebp - 0xd8], eax
    mov eax, dword [ecx + 4]
    mov bx, word [ecx + 0xc]
    mov dword [ebp - 0xdc], eax
    test bx, 0x101
    je near loc_2837c
    mov esi, ebx
    and esi, 0x30
    cmp si, 0x10
    jb near loc_2837c
    jbe near loc_2837c
    cmp si, 0x20
    jne near loc_2837c
    mov eax, dword [ecx + 0xc]
    mov edi, dword [ecx + 0x14]
    sar eax, 0x10
    sar edi, 0x18
    mov ebx, dword [nosplit eax*4 + 0x173268]
    mov edx, dword [nosplit eax*4 + 0x173268]
    sar ebx, 8
    sar edx, 0x10
    and ebx, strict dword 0xff
    and edx, strict dword 0xff
    mov dword [ebp - 0x30], ebx
    movsx edx, dl
    mov bl, byte [ebp - 0x30]
    add edi, edx
    movsx esi, bl
    mov dx, word [ecx + 0xc]
    mov ebx, dword [ecx + 0x13]
    xor dh, dh
    sar ebx, 0x18
    and dl, 4
    add esi, ebx
    test dx, dx
    jle short loc_27f2a
    neg esi
loc_27f2a:
    mov dx, word [ecx + 0xc]
    xor dh, dh
    and dl, 8
    test dx, dx
    jle short loc_27f3a
    neg edi
loc_27f3a:
    mov edx, dword [ecx + 0x1a]
    sar edx, 0x10
    mov dword [ebp - 0x9c], edx
    add edx, strict dword 0x200
    and edx, strict dword 0x7ff
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    sar edx, 0x10
    mov dword [ebp - 0xc8], edx
    mov edx, dword [ebp - 0x9c]
    mov edx, dword [nosplit edx*2 + 0x1bd566]
    sar edx, 0x10
    mov dword [ebp - 0xcc], edx
    mov edx, dword [nosplit eax*2 + 0x17cee6]
    mov eax, dword [nosplit eax*2 + 0x1816e6]
    sar eax, 0x10
    sar edx, 0x10
    mov dword [ebp - 0xd4], eax
    xor eax, eax
    mov dword [ebp - 0xd0], edx
    mov al, byte [ecx + 0x15]
    xor edx, edx
    mov dword [ebp - 0xe4], eax
    mov eax, dword [ebp - 0xd0]
    mov dl, byte [ecx + 0x14]
    sar eax, 1
    mov ecx, edx
    add eax, esi
    imul ecx, eax
    mov eax, dword [ebp - 0xd4]
    mov dword [ebp - 0xe0], edx
    sar eax, 1
    mov edx, dword [ebp - 0xe4]
    add eax, edi
    imul edx, eax
    mov esi, dword [ebp - 0xc8]
    mov eax, dword [ebp - 0xcc]
    mov dword [ebp - 0xc4], edx
    mov edi, edx
    mov edx, ecx
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [ebp - 0xd8]
    mov esi, dword [ebp - 0xc8]
    mov edi, ecx
    neg esi
    add edx, eax
    mov eax, dword [ebp - 0xcc]
    mov dword [ebp - 0x30], edx
    mov edx, dword [ebp - 0xc4]
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov esi, dword [ebp - 0xdc]
    mov ecx, dword [ebp - 0xd0]
    add esi, eax
    imul ecx, dword [ebp - 0xe0]
    mov eax, dword [ebp - 0xcc]
    mov edx, ecx
    imul edx
    shrd eax, edx, 0x10
    mov edx, dword [ebp - 0x30]
    sub edx, eax
    mov eax, dword [ebp - 0xc8]
    mov dword [ebp - 0xa8], edx
    mov edx, ecx
    imul edx
    shrd eax, edx, 0x10
    lea edx, [esi + eax]
    mov ecx, dword [ebp - 0xd4]
    mov dword [ebp - 0xac], edx
    imul ecx, dword [ebp - 0xe4]
    mov eax, dword [ebp - 0xc8]
    mov edx, ecx
    imul edx
    shrd eax, edx, 0x10
    mov dword [ebp - 0x9c], eax
    mov ebx, eax
    mov eax, dword [ebp - 0xa8]
    neg ebx
    add eax, ebx
    mov dword [ebp - 0xb0], eax
    mov eax, dword [ebp - 0x30]
    mov edi, dword [ebp - 0x118]
    add eax, ebx
    mov edx, ecx
    mov dword [ebp - 0xb8], eax
    mov eax, dword [ebp - 0xcc]
    mov dword [ebp - 0x9c], ebx
    imul edx
    shrd eax, edx, 0x10
    mov dword [ebp - 0x9c], eax
    mov ebx, eax
    mov eax, dword [ebp - 0xac]
    neg ebx
    mov ecx, dword [ebp - 0x30]
    add eax, ebx
    mov dword [ebp - 0x9c], ebx
    mov dword [ebp - 0xb4], eax
    lea eax, [ebx + esi]
    sub ecx, edi
    mov dword [ebp - 0xbc], eax
    mov eax, dword [ebp - 0x114]
    mov edi, dword [ebp - 0xfc]
    sub esi, eax
    mov edx, dword [ebp - 0xf8]
    mov dword [ebp - 0x48], esi
    mov eax, ecx
    neg esi
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edi, dword [ebp - 0x104]
    mov edx, dword [ebp - 0x100]
    mov dword [ebp - 0x90], eax
    mov esi, ecx
    mov eax, dword [ebp - 0x48]
    mov ecx, dword [ebp - 0xa8]
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [ebp - 0x118]
    mov ebx, dword [ebp - 0x114]
    mov edi, dword [ebp - 0xfc]
    mov dword [ebp - 0x8c], eax
    mov eax, dword [ebp - 0xac]
    sub ecx, edx
    sub eax, ebx
    mov edx, dword [ebp - 0xf8]
    mov esi, eax
    mov dword [ebp - 0x48], eax
    neg esi
    mov eax, ecx
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edi, dword [ebp - 0x104]
    mov edx, dword [ebp - 0x100]
    mov dword [ebp - 0x88], eax
    mov dword [ebp - 0xa8], eax
    mov esi, ecx
    mov eax, dword [ebp - 0x48]
    mov ecx, dword [ebp - 0xb0]
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov esi, dword [ebp - 0x118]
    mov edi, dword [ebp - 0x114]
    mov edx, dword [ebp - 0xf8]
    mov dword [ebp - 0x84], eax
    mov dword [ebp - 0xac], eax
    mov eax, dword [ebp - 0xb4]
    sub ecx, esi
    sub eax, edi
    mov edi, dword [ebp - 0xfc]
    mov esi, eax
    mov dword [ebp - 0x48], eax
    neg esi
    mov eax, ecx
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edi, dword [ebp - 0x104]
    mov edx, dword [ebp - 0x100]
    mov dword [ebp - 0x80], eax
    mov esi, ecx
    mov eax, dword [ebp - 0x48]
    mov ecx, dword [ebp - 0xb8]
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov dword [ebp - 0x7c], eax
    mov eax, dword [ebp - 0x118]
    mov edx, dword [ebp - 0x114]
    sub ecx, eax
    mov eax, dword [ebp - 0xbc]
    mov edi, dword [ebp - 0xfc]
    sub eax, edx
    mov edx, dword [ebp - 0xf8]
    mov esi, eax
    mov dword [ebp - 0x48], eax
    neg esi
    mov eax, ecx
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov dword [ebp - 0x78], eax
    mov edi, dword [ebp - 0x104]
    mov edx, dword [ebp - 0x100]
    mov eax, dword [ebp - 0x48]
    mov esi, ecx
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    movzx esi, byte [ebp - 0xc]
    mov ecx, dword [ebp - 0x84]
    mov ebx, dword [ebp - 0x88]
    mov edi, eax
    mov eax, dword [0x216f88]
    mov edx, dword [0x216f84]
    shl eax, 0xb
    shl edx, 0xb
    mov dword [ebp - 0x30], eax
    add ebx, eax
    mov eax, dword [ebp - 0x8c]
    add ecx, edx
    add edx, eax
    mov eax, dword [ebp - 0x90]
    push esi
    add eax, dword [ebp - 0x30]
    call DRAW_LINE_256
    mov ecx, dword [ebp - 0x7c]
    mov ebx, dword [ebp - 0x80]
    mov eax, dword [0x216f88]
    mov edx, dword [0x216f84]
    shl eax, 0xb
    shl edx, 0xb
    mov dword [ebp - 0x30], eax
    add ebx, eax
    mov eax, dword [ebp - 0x84]
    add ecx, edx
    add edx, eax
    mov eax, dword [ebp - 0x88]
    push esi
    add eax, dword [ebp - 0x30]
    call DRAW_LINE_256
    mov ebx, dword [ebp - 0x78]
    mov eax, dword [0x216f84]
    mov edx, dword [ebp - 0x7c]
    shl eax, 0xb
    push esi
    mov dword [ebp - 0x30], eax
    lea ecx, [eax + edi]
    add edx, dword [ebp - 0x30]
    mov eax, dword [0x216f88]
    mov dword [ebp - 0x30], edx
    shl eax, 0xb
    mov edx, dword [ebp - 0x80]
    add ebx, eax
    add eax, edx
    mov edx, dword [ebp - 0x30]
    call DRAW_LINE_256
    mov ecx, dword [ebp - 0x8c]
    mov eax, dword [0x216f84]
    mov ebx, dword [0x216f88]
    push esi
    mov esi, dword [ebp - 0x90]
    shl eax, 0xb
    shl ebx, 0xb
    add ecx, eax
    lea edx, [edi + eax]
    mov eax, dword [ebp - 0x78]
    add esi, ebx
    add eax, ebx
    mov ebx, esi
    call DRAW_LINE_256
loc_2837c:
    mov eax, dword [ebp - 0x24]
    mov eax, dword [nosplit eax*2 + 0x18af66]
    sar eax, 0x10
    mov dword [ebp - 0x24], eax
    test eax, eax
    jge near loc_27e4c
loc_28394:
    mov ebx, dword [ebp - 0x58]
    mov ecx, dword [ebp - 0x1c]
    add ebx, 2
    inc ecx
    mov dword [ebp - 0x58], ebx
    mov dword [ebp - 0x1c], ecx
loc_283a4:
    mov eax, dword [0x217fcc]
    mov edi, dword [ebp - 0x1c]
    sar eax, 0x10
    cmp eax, edi
    jg near loc_27e14
    xor eax, eax
    mov dword [ebp - 0x20], eax
    mov dword [ebp - 0x11c], eax
    jmp near loc_285e4
loc_283c7:
    mov eax, esi
    mov ecx, esi
    xor edx, edx
    sar eax, 3
    and ecx, 7
    mov dl, byte [eax + 0x1694e8]
    mov eax, 1
    shl eax, cl
    test edx, eax
    je near loc_285ce
    mov eax, dword [ebp - 0x11c]
    mov edx, dword [ebp - 0x11c]
    mov eax, dword [eax + 0x20a066]
    mov edx, dword [edx + 0x20a068]
    sar eax, 0x10
    sar edx, 0x10
    mov edi, 0xffffffff
    lea ebx, [eax + edx]
    mov dword [ebp - 0x2c], edi
    mov dword [ebp - 0x50], ebx
    mov edx, eax
    mov ebx, 0x1be568
    shl edx, 5
    mov dword [ebp - 0x28], eax
    add ebx, edx
    mov edx, dword [ebp - 0x50]
    mov dword [ebp - 0x54], ebx
    cmp eax, edx
    jge near loc_285ce
loc_28431:
    mov eax, dword [ebp - 0x54]
    cmp word [eax + 0xa], 0
    jge near loc_285b3
    mov eax, dword [eax + 0xe]
    sar eax, 0x10
    add eax, eax
    cmp word [eax + 0x17cee8], 0
    je near loc_285b3
    cmp word [eax + 0x1816e8], 0
    je near loc_285b3
    mov eax, dword [ebp - 0x28]
    cmp eax, dword [ebp - 0x2c]
    jne short loc_28482
    mov eax, dword [ebp - 0xa8]
    mov dword [ebp - 0x10c], eax
    mov eax, dword [ebp - 0xac]
    jmp near loc_28503
loc_28482:
    mov ecx, dword [ebp - 0x54]
    mov eax, dword [ebp - 0x118]
    mov ecx, dword [ecx]
    sub ecx, eax
    mov eax, dword [ebp - 0x54]
    mov edx, dword [ebp - 0x114]
    mov eax, dword [eax + 4]
    mov edi, dword [ebp - 0xfc]
    sub eax, edx
    mov edx, dword [ebp - 0xf8]
    mov esi, eax
    mov dword [ebp - 0x30], eax
    neg esi
    mov eax, ecx
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [0x216f88]
    mov edi, dword [ebp - 0x104]
    shl edx, 0xb
    mov esi, ecx
    add eax, edx
    mov edx, dword [ebp - 0x100]
    mov dword [ebp - 0x10c], eax
    mov eax, dword [ebp - 0x30]
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [0x216f84]
    shl edx, 0xb
    add eax, edx
loc_28503:
    mov dword [ebp - 0x44], eax
    mov eax, dword [ebp - 0x54]
    mov eax, dword [eax + 6]
    sar eax, 0x10
    mov dword [ebp - 0x2c], eax
    shl eax, 5
    mov ebx, dword [ebp - 0x118]
    add eax, strict dword 0x1be568
    mov esi, dword [ebp - 0x114]
    mov edi, dword [ebp - 0xfc]
    mov ecx, dword [eax]
    mov eax, dword [eax + 4]
    mov edx, dword [ebp - 0xf8]
    sub eax, esi
    sub ecx, ebx
    mov esi, eax
    mov dword [ebp - 0x30], eax
    neg esi
    mov eax, ecx
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [0x216f88]
    mov edi, dword [ebp - 0x104]
    shl edx, 0xb
    mov esi, ecx
    add eax, edx
    mov edx, dword [ebp - 0x100]
    mov dword [ebp - 0xa8], eax
    mov eax, dword [ebp - 0x30]
    imul edx
    mov ebx, eax
    mov eax, esi
    mov esi, edx
    imul edi
    add eax, ebx
    adc edx, esi
    shrd eax, edx, 0x10
    mov edx, dword [0x216f84]
    push byte 0x18
    shl edx, 0xb
    mov ebx, dword [ebp - 0xa8]
    add eax, edx
    mov edx, dword [ebp - 0x44]
    mov dword [ebp - 0xac], eax
    mov ecx, eax
    mov eax, dword [ebp - 0x10c]
    call DRAW_LINE_256
loc_285b3:
    mov ebx, dword [ebp - 0x28]
    mov ecx, dword [ebp - 0x54]
    mov esi, dword [ebp - 0x50]
    inc ebx
    add ecx, 0x20
    mov dword [ebp - 0x28], ebx
    mov dword [ebp - 0x54], ecx
    cmp ebx, esi
    jl near loc_28431
loc_285ce:
    mov edi, dword [ebp - 0x11c]
    mov eax, dword [ebp - 0x20]
    add edi, 0x28
    inc eax
    mov dword [ebp - 0x11c], edi
    mov dword [ebp - 0x20], eax
loc_285e4:
    mov eax, dword [0x217fcc]
    mov esi, dword [ebp - 0x20]
    sar eax, 0x10
    cmp eax, esi
    jg near loc_283c7
    mov si, word [0x216f8e]
    test si, si
    jl near loc_28769
loc_28607:
    movsx edi, si
    mov ax, word [nosplit edi*2 + 0x18cf68]
    imul edi, edi, 0x2c
    mov edx, dword [ebp - 0x118]
    mov ecx, dword [ebp - 0x114]
    mov dword [ebp - 0x10], eax
    mov esi, dword [edi + 0x191368]
    mov eax, dword [ebp - 0x1a]
    sub esi, edx
    mov edx, dword [edi + 0x191382]
    sar eax, 0x10
    sar edx, 0x10
    mov ebx, dword [edi + 0x19136c]
    sub edx, eax
    sub ebx, ecx
    mov eax, edx
    mov ecx, 0x10
    and eax, strict dword 0x7ff
    mov edx, dword [ebp - 0xf8]
    mov dword [ebp - 0xf4], eax
    mov eax, esi
    imul edx
    shrd eax, edx, cl
    mov edx, dword [ebp - 0xfc]
    mov dword [ebp - 0x30], eax
    mov eax, ebx
    imul edx
    shrd eax, edx, cl
    mov edx, dword [ebp - 0x30]
    sub edx, eax
    mov dword [ebp - 0x34], edx
    mov eax, ebx
    mov edx, dword [ebp - 0x100]
    imul edx
    shrd eax, edx, cl
    mov edx, dword [ebp - 0x104]
    mov ebx, eax
    mov eax, esi
    imul edx
    shrd eax, edx, cl
    mov si, word [edi + 0x191376]
    add ebx, eax
    movsx eax, si
    imul eax, eax, 0x2c
    mov edx, dword [0x216f6c]
    mov dword [ebp - 0x3c], ebx
    mov al, byte [eax + 0x19137d]
    and eax, strict dword 0xff
    mov edi, dword [ebp - 0x110]
    inc eax
    imul eax, edi
    imul edx
    shrd eax, edx, cl
    mov edx, eax
    cmp eax, strict dword 0x55f0
    jge short loc_286da
    mov edx, 0x55f0
    jmp short loc_286e6
loc_286da:
    cmp eax, strict dword 0x20000
    jle short loc_286e6
    mov edx, 0x20000
loc_286e6:
    mov ebx, dword [0x215c84]
    push ebx
    mov ecx, dword [0x215c8c]
    push ecx
    mov edi, dword [0x215c88]
    mov eax, dword [0x215c90]
    push edi
    movsx ebx, si
    push eax
    imul eax, ebx, 0x2c
    mov cx, word [eax + 0x191374]
    xor ch, ch
    and cl, 2
    movsx ecx, cx
    sar ecx, 1
    push ecx
    xor ecx, ecx
    mov cl, byte [eax + 0x191379]
    mov eax, dword [eax + 0x191375]
    push ecx
    sar eax, 0x18
    mov esi, dword [0x216f84]
    push eax
    shl esi, 0xf
    mov eax, dword [ebp - 0x3c]
    push ebx
    shl eax, 4
    mov ebx, dword [ebp - 0x34]
    add esi, eax
    mov eax, dword [0x216f88]
    shl ebx, 4
    shl eax, 0xf
    mov ecx, dword [ebp - 0xf4]
    add eax, ebx
    mov ebx, edx
    mov edx, esi
    mov esi, dword [ebp - 0x10]
    call ROTATE_SPRITE
    test si, si
    jge near loc_28607
loc_28769:
    mov si, word [0xcf658]
    test si, si
    jl near loc_28ab8
loc_28779:
    cmp byte [0xbf576], 0
    je short loc_2878f
    cmp si, word [0xbf562]
    je near loc_28aa4
loc_2878f:
    movsx eax, si
    imul eax, eax, strict dword 0x623
    mov eax, dword [eax + 0x8c106]
    sar eax, 0x10
    imul eax, eax, 0x2c
    mov edx, dword [ebp - 0x118]
    mov edi, dword [eax + 0x191368]
    mov ebx, dword [ebp - 0x114]
    sub edi, edx
    mov edx, dword [eax + 0x19136c]
    mov eax, dword [eax + 0x191382]
    sub edx, ebx
    mov ebx, dword [ebp - 0x1a]
    sar eax, 0x10
    sar ebx, 0x10
    sub eax, ebx
    mov dword [ebp - 0x4c], edx
    mov ebx, eax
    mov ax, word [0xbf562]
    and ebx, strict dword 0x7ff
    cmp si, ax
    jne short loc_287ee
    xor edi, edi
    xor ebx, ebx
    mov dword [ebp - 0x4c], edi
loc_287ee:
    mov ecx, 0x10
    mov edx, dword [ebp - 0xf8]
    mov eax, edi
    imul edx
    shrd eax, edx, cl
    mov edx, dword [ebp - 0xfc]
    mov dword [ebp - 0x30], eax
    mov eax, dword [ebp - 0x4c]
    imul edx
    shrd eax, edx, cl
    mov edx, dword [ebp - 0x30]
    sub edx, eax
    mov eax, dword [ebp - 0x4c]
    mov dword [ebp - 0x38], edx
    mov edx, dword [ebp - 0x100]
    imul edx
    shrd eax, edx, cl
    mov edx, dword [ebp - 0x104]
    mov dword [ebp - 0x30], eax
    mov eax, edi
    imul edx
    shrd eax, edx, cl
    mov edx, dword [ebp - 0x30]
    add edx, eax
    mov dword [ebp - 0x40], edx
    cmp si, word [0xbf562]
    je short loc_28855
    cmp dword [0xbfb4b], 1
    jne near loc_28aa4
loc_28855:
    movsx eax, si
    imul eax, eax, strict dword 0x623
    cmp dword [eax + 0x8c3bd], 0
    je short loc_2886e
    mov edi, 0x1c01
    jmp short loc_288b6
loc_2886e:
    cmp dword [eax + 0x8c3e1], 0
    je short loc_2887e
    mov edi, 0x1c17
    jmp short loc_288b6
loc_2887e:
    mov edx, dword [eax + 0x8c106]
    sar edx, 0x10
    imul edx, edx, 0x2c
    cmp word [edx + 0x191388], 0x10
    jle short loc_288b1
    cmp byte [eax + 0x8c352], 0
    je short loc_288b1
    mov edi, dword [0x216f7c]
    sar edi, 4
    and edi, 3
    add edi, strict dword 0xf00
    jmp short loc_288b6
loc_288b1:
    mov edi, 0xf00
loc_288b6:
    movsx edx, si
    imul edx, edx, strict dword 0x623
    mov eax, dword [edx + 0x8c06c]
    sub eax, dword [edx + 0x8c02c]
    test eax, eax
    jns short loc_288d1
    neg eax
loc_288d1:
    mov edx, dword [edx + 0x8c106]
    sar edx, 0x10
    imul edx, edx, 0x2c
    mov ecx, dword [0x216f6c]
    sar eax, 8
    mov dword [ebp - 0x30], ecx
    mov dl, byte [edx + 0x19137d]
    and edx, strict dword 0xff
    add eax, edx
    imul eax, dword [ebp - 0x110]
    mov ecx, 0x10
    mov edx, dword [ebp - 0x30]
    imul edx
    shrd eax, edx, cl
    mov edx, eax
    cmp eax, strict dword 0x55f0
    jge short loc_2891b
    mov eax, 0x55f0
    jmp short loc_28927
loc_2891b:
    cmp eax, strict dword 0x20000
    jle short loc_28927
    mov eax, 0x20000
loc_28927:
    movsx edx, si
    imul edx, edx, strict dword 0x623
    mov ecx, dword [ebp - 0x38]
    shl ecx, 4
    mov dword [ebp - 0x6c], ecx
    mov ecx, dword [0x216f84]
    shl ecx, 0xf
    mov dword [ebp - 0x120], ecx
    mov ecx, dword [ebp - 0x40]
    mov dword [ebp - 0x74], edx
    mov edx, eax
    shl ecx, 4
    sar edx, 1
    mov dword [ebp - 0x68], ecx
    mov dword [ebp - 0x70], edx
    mov edx, dword [0x216f88]
    mov ecx, dword [ebp - 0x6c]
    shl edx, 0xf
    add ecx, edx
    mov edx, dword [ebp - 0x68]
    mov dword [ebp - 0x64], ecx
    mov ecx, dword [ebp - 0x120]
    add edx, ecx
    mov dword [ebp - 0x60], edx
    mov edx, dword [ebp - 0x74]
    cmp dword [edx + 0x8c3bd], 0
    je short loc_289df
    mov edx, dword [0x215c84]
    push edx
    mov ecx, dword [0x215c8c]
    push ecx
    mov eax, dword [0x215c88]
    push eax
    mov eax, dword [ebp - 0x74]
    mov eax, dword [eax + 0x8c106]
    sar eax, 0x10
    imul eax, eax, 0x2c
    mov edx, dword [0x215c90]
    push edx
    mov dx, word [eax + 0x191374]
    xor dh, dh
    and dl, 2
    movsx edx, dx
    sar edx, 1
    push edx
    xor edx, edx
    mov dl, byte [eax + 0x191379]
    mov eax, dword [eax + 0x191375]
    push edx
    sar eax, 0x18
    push eax
    mov ecx, ebx
    mov ebx, dword [ebp - 0x70]
    jmp near loc_28a98
loc_289df:
    cmp dword [edx + 0x8c3e1], 0
    je short loc_28a3d
    mov eax, dword [0x215c84]
    push eax
    mov edx, dword [0x215c8c]
    push edx
    mov ecx, dword [0x215c88]
    push ecx
    mov eax, dword [0x215c90]
    push eax
    mov eax, dword [ebp - 0x74]
    mov eax, dword [eax + 0x8c106]
    sar eax, 0x10
    imul eax, eax, 0x2c
    mov dx, word [eax + 0x191374]
    xor dh, dh
    and dl, 2
    movsx edx, dx
    sar edx, 1
    push edx
    xor edx, edx
    mov dl, byte [eax + 0x191379]
    mov eax, dword [eax + 0x191375]
    push edx
    sar eax, 0x18
    push eax
    mov ecx, ebx
    mov ebx, dword [ebp - 0x70]
    jmp short loc_28a98
loc_28a3d:
    mov edx, dword [0x215c84]
    push edx
    mov ecx, dword [0x215c8c]
    push ecx
    mov edx, dword [0x215c88]
    push edx
    mov edx, dword [ebp - 0x74]
    mov edx, dword [edx + 0x8c106]
    sar edx, 0x10
    imul edx, edx, 0x2c
    mov ecx, dword [0x215c90]
    push ecx
    mov cx, word [edx + 0x191374]
    xor ch, ch
    and cl, 2
    mov word [ebp - 0x14], cx
    mov ecx, dword [ebp - 0x16]
    sar ecx, 0x10
    sar ecx, 1
    push ecx
    xor ecx, ecx
    mov cl, byte [edx + 0x191379]
    mov edx, dword [edx + 0x191375]
    push ecx
    sar edx, 0x18
    push edx
    mov ecx, ebx
    mov ebx, eax
loc_28a98:
    push edi
    mov edx, dword [ebp - 0x60]
    mov eax, dword [ebp - 0x64]
    call ROTATE_SPRITE
loc_28aa4:
    movsx esi, si
    mov si, word [nosplit esi*2 + 0xcf540]
    test si, si
    jge near loc_28779
loc_28ab8:
    lea esp, [ebp - 8]
    pop edi
    pop esi
    pop ebp
    ret

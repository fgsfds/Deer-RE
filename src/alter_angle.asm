bits 32
org 0x1d1e4

%define GAME_RANDOM 0x50fe0
%define HITSCAN 0x414ef
%define KRAND 0x46fa0
%define CAN_SEE 0x41280
%define GET_ANGLE 0x3b4fc
%define GET_INC_ANGLE 0x19ff0
%define BADGUY 0x14814
%define PARSE 0x1e3e8
%define SET_SPRITE 0x40b6d
%define DELETE_SPRITE 0x40ecd
%define GET_CEILING_Z_OF_SLOPE 0x4dde9
%define GET_FLOOR_Z_OF_SLOPE 0x4decc
%define MOVE_TRACE_1 0x28ac
%define MOVE_TRACE_2 0x28b4
%define MOVE_TRACE_3 0x28bc
%define MOVE_TRACE_4 0x28c4
%define DODGE_TRACE 0x28a0
%define INSTRUCTION_POINTER 0xbd768
%define SPRITE_X 0x191368
%define SPRITE_Y 0x19136c
%define SPRITE_Z 0x191370


%define furthest_angle 0x1cf14

alter_angle:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0xc
    mov ecx, eax
    mov eax, dword [0xc3360]
    mov ebx, dword [0xc3364]
    mov edx, dword [eax + 4]
    mov esi, dword [eax]
    mov edi, dword [ebx + 0x1e]
    mov dword [ebp - 0x20], edx
    mov ax, word [ebx + 0x1c]
    sar edi, 0x10
    mov word [ebp - 0x18], ax
    mov edx, dword [edx]
    mov eax, 5
    sub edx, edi
    mov dword [ebp - 0x1c], eax
    mov eax, edx
    sar edx, 0x1f
    idiv dword [ebp - 0x1c]
    and esi, 0x1f
    add eax, edi
    mov dx, word [ebx + 0x24]
    mov word [ebx + 0x20], ax
    cmp dx, 0x288
    jge short loc_1d261
    mov edx, dword [ebp - 0x20]
    mov edi, dword [ebx + 0x22]
    mov edx, dword [edx + 4]
    sar edi, 0x10
    shl edx, 4
    mov eax, 5
    sub edx, edi
    mov dword [ebp - 0x1c], eax
    mov eax, edx
    sar edx, 0x1f
    idiv dword [ebp - 0x1c]
    add eax, edi
    mov word [ebx + 0x24], ax
loc_1d261:
    test ch, 0x40
    je short loc_1d27b
    mov eax, dword [0xc3364]
    mov dx, word [0x93bc]
    mov word [eax + 0x1c], dx
    jmp near loc_1d3cd
loc_1d27b:
    test ch, 2
    je near loc_1d3cd
    mov eax, dword [0xc3374]
    sar eax, 0x10
    imul eax, eax, strict dword 0x623
    mov edx, dword [0xc3364]
    mov ax, word [eax + 0x8c108]
    mov word [edx + 0x1e], ax
    mov ebx, dword [edx + 0x1c]
    sar ebx, 0x10
    lea eax, [ebx*4]
    sub eax, ebx
    shl eax, 2
    sub eax, ebx
    shl eax, 2
    cmp word [eax + 0x191376], 0xf05
    jne short loc_1d2f9
    mov ebx, dword [0xc3372]
    sar ebx, 0x10
    lea eax, [ebx*8]
    add eax, ebx
    shl eax, 3
    sub eax, ebx
    mov edi, dword [edx + 4]
    mov ebx, eax
    mov eax, dword [eax + 0x20457]
    sub eax, edi
    mov edi, eax
    mov eax, dword [ebx + 0x20453]
    mov ebx, dword [edx]
    mov edx, edi
    sub eax, ebx
    jmp short loc_1d310
loc_1d2f9:
    mov ebx, dword [eax + SPRITE_Y]
    mov edi, dword [edx + 4]
    mov eax, dword [eax + SPRITE_X]
    sub ebx, edi
    mov edi, dword [edx]
    mov edx, ebx
    sub eax, edi
loc_1d310:
    call GET_ANGLE
    mov ebx, eax
    mov eax, dword [0xc3364]
    cmp word [eax + 0x20], 0
    je near loc_1d3c4
    cmp word [eax + 0xe], 0x1334
    je near loc_1d3c4
    mov eax, dword [ebp - 0x1a]
    movsx edx, bx
    sar eax, 0x10
    call GET_INC_ANGLE
    cmp esi, 2
    jge short loc_1d391
    cwde
    test eax, eax
    jns short loc_1d34d
    neg eax
loc_1d34d:
    cmp eax, strict dword 0x100
    jge near loc_1d3cd
    call KRAND
    xor al, al
    mov edx, 0x80
    and ah, 1
    sub edx, eax
    mov eax, dword [0xc3364]
    add word [eax + 0x1c], dx
    mov eax, dword [0xc3372]
    sar eax, 0x10
    call 0x295e8
    cmp eax, strict dword 0x34c
    jge short loc_1d3cd
    mov eax, dword [0xc3364]
    sub word [eax + 0x1c], dx
    jmp short loc_1d3cd
loc_1d391:
    cmp esi, 0x12
    jle short loc_1d3cd
    cmp esi, 0x1a
    jge short loc_1d3cd
    movsx edx, ax
    sar edx, 2
    mov eax, edx
    test eax, eax
    jns short loc_1d3a9
    neg eax
loc_1d3a9:
    cmp eax, strict dword 0x80
    jl short loc_1d3c4
    mov ebx, dword [0xc3364]
    mov eax, dword [ebx + 0x1a]
    sar eax, 0x10
    add eax, edx
    mov word [ebx + 0x1c], ax
    jmp short loc_1d3cd
loc_1d3c4:
    mov eax, dword [0xc3364]
    mov word [eax + 0x1c], bx
loc_1d3cd:
    cmp esi, 1
    jge short loc_1d432
    mov ebx, 2
    test ch, 4
    je short loc_1d413
    mov eax, dword [0xc3372]
    mov edx, 2
    sar eax, 0x10
    call furthest_angle
    mov edx, eax
    mov eax, dword [0xc3364]
    mov word [eax + 0x1c], dx
    mov edx, dword [0xc3374]
    sar edx, 0x10
    imul edx, edx, strict dword 0x623
    mov dx, word [edx + 0x8c108]
    mov word [eax + 0x1e], dx
loc_1d413:
    test cl, 0x80
    je short loc_1d432
    mov eax, dword [0xc3372]
    movsx edx, bx
    sar eax, 0x10
    call furthest_angle
    mov edx, dword [0xc3364]
    mov word [edx + 0x1c], ax
loc_1d432:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret


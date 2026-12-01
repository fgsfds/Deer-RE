bits 32
org 0x23d70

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

update_interpolations:
    push ebp
    mov ebp, esp
    push ebx
    push edx
    mov edx, dword [0x93b0]
    dec edx
    test edx, edx
    jl short loc_23d9d
    lea eax, [edx*4]
loc_23d87:
    mov ebx, dword [eax + 0x19040]
    sub eax, 4
    mov ebx, dword [ebx]
    dec edx
    mov dword [eax + 0x17004], ebx
    test eax, eax
    jge short loc_23d87
loc_23d9d:
    lea esp, [ebp - 8]
    pop edx
    pop ebx
    pop ebp
    ret

set_interpolation:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    mov ecx, dword [0x93b0]
    mov ebx, eax
    cmp ecx, strict dword 0x800
    jge short loc_23de9
    lea edx, [ecx - 1]
    test edx, edx
    jl short loc_23dd8
    lea eax, [edx*4]
loc_23dc8:
    cmp ebx, dword [eax + 0x19040]
    je short loc_23de9
    sub eax, 4
    dec edx
    test eax, eax
    jge short loc_23dc8
loc_23dd8:
    mov dword [nosplit ecx*4 + 0x19040], ebx
    inc ecx
    mov edx, dword [ebx]
    mov dword [nosplit ecx*4 + 0x16ffc], edx
loc_23de9:
    mov dword [0x93b0], ecx
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    nop

stop_interpolation:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 4
    mov ecx, dword [0x93b0]
    mov dword [ebp - 0x18], eax
    mov edx, dword [0x93b4]
    lea ebx, [ecx - 1]
    cmp ebx, edx
    jl short loc_23e6b
    mov edi, dword [0x93b4]
    lea eax, [ebx*4]
    lea edx, [ecx*4]
    shl edi, 2
loc_23e30:
    mov esi, dword [eax + 0x19040]
    cmp esi, dword [ebp - 0x18]
    jne short loc_23e63
    mov esi, dword [edx + 0x16ffc]
    mov dword [eax + 0x17000], esi
    mov esi, dword [edx + 0x14ffc]
    sub edx, 4
    mov dword [eax + 0x15000], esi
    mov esi, dword [edx + 0x19040]
    dec ecx
    mov dword [eax + 0x19040], esi
loc_23e63:
    sub eax, 4
    dec ebx
    cmp eax, edi
    jge short loc_23e30
loc_23e6b:
    mov dword [0x93b0], ecx
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    nop

do_interpolations:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 4
    mov edi, eax
    mov esi, dword [0x93b0]
    xor ecx, ecx
    dec esi
    mov dword [ebp - 0x18], ecx
    test esi, esi
    jl short loc_23ee4
    lea ebx, [esi*4]
loc_23ea0:
    mov eax, dword [ebx + 0x19040]
    mov edx, dword [eax]
    mov dword [ebx + 0x15000], edx
    mov edx, ecx
    mov ecx, dword [eax]
    sub ecx, dword [ebx + 0x17000]
    cmp edx, ecx
    je short loc_23ec9
    mov edx, edi
    mov eax, ecx
    imul edx
    shrd eax, edx, 0x10
    mov dword [ebp - 0x18], eax
loc_23ec9:
    mov eax, dword [ebp - 0x18]
    mov edx, dword [ebx + 0x17000]
    add edx, eax
    mov eax, dword [ebx + 0x19040]
    sub ebx, 4
    dec esi
    mov dword [eax], edx
    test ebx, ebx
    jge short loc_23ea0
loc_23ee4:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    db 0x8b, 0xc0            ; mov eax, eax alignment

restore_interpolations:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    mov edx, dword [0x93b0]
    dec edx
    test edx, edx
    jl short loc_23f1e
    lea eax, [edx*4]
loc_23f08:
    mov ecx, dword [eax + 0x19040]
    mov ebx, dword [eax + 0x15000]
    sub eax, 4
    dec edx
    mov dword [ecx], ebx
    test eax, eax
    jge short loc_23f08
loc_23f1e:
    lea esp, [ebp - 0xc]
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
    db 0x8b, 0xc0            ; mov eax, eax alignment

ceiling_space:
    push ebp
    mov ebp, esp
    push edx
    movsx edx, ax
    lea eax, [edx*4]
    add eax, edx
    shl eax, 3
    test byte [eax + 0x20a074], 1
    je short loc_23f69
    cmp byte [eax + 0x20a07d], 0
    jne short loc_23f69
    mov ax, word [eax + 0x20a078]
    cmp ax, strict word 0x3fe
    jb short loc_23f69
    jbe short loc_23f62
    cmp ax, strict word 0x402
    jne short loc_23f69
loc_23f62:
    mov eax, 1
    jmp short loc_23f6b
loc_23f69:
    xor eax, eax
loc_23f6b:
    lea esp, [ebp - 4]
    pop edx
    pop ebp
    ret
    lea eax, [byte eax + 0]

floor_space:
    push ebp
    mov ebp, esp
    push edx
    movsx edx, ax
    lea eax, [edx*4]
    add eax, edx
    shl eax, 3
    test byte [eax + 0x20a076], 1
    je short loc_23fb5
    cmp byte [eax + 0x20a07d], 0
    jne short loc_23fb5
    mov ax, word [eax + 0x20a080]
    cmp ax, strict word 0x3fe
    jb short loc_23fb5
    jbe short loc_23fae
    cmp ax, strict word 0x402
    jne short loc_23fb5
loc_23fae:
    mov eax, 1
    jmp short loc_23fb7
loc_23fb5:
    xor eax, eax
loc_23fb7:
    lea esp, [ebp - 4]
    pop edx
    pop ebp
    ret
    lea eax, [byte eax + 0]

add_ammo:
    push ebp
    mov ebp, esp
    mov eax, 0x28e0
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    lea eax, [byte eax + 0]

add_weapon:
    push ebp
    mov ebp, esp
    mov eax, 0x28f8
    call PRINT_NOTICE
    mov esp, ebp
    pop ebp
    ret
    lea eax, [byte eax + 0]


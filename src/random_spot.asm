bits 32
org 0x517ac

%define SET_DEBUG_LOCATION 0x5ab32
%define PRINTF 0x5ac04
%define DELETE_SPRITE 0x40ecd
%define GET_ANGLE 0x3b4fc

random_spot:
    push ebp
    mov ebp, esp
    push ecx
    push esi
    push edi
    sub esp, 0x10
    mov dword [ebp - 0x14], eax
    mov dword [ebp - 0x18], edx
    mov dword [ebp - 0x1c], ebx
    mov dx, word [0x217fce]
    test dx, dx
    jl near loc_51858
    cmp dx, 0x400
    jge near loc_51858
    xor ecx, ecx
    mov dword [ebp - 0x10], ecx
loc_517de:
    call 0x50fe0
    and eax, strict dword 0x7ff
    lea esi, [eax + 1]
    imul esi, esi, 0x64
    call 0x50fe0
    and eax, strict dword 0x7ff
    lea edi, [eax + 1]
    imul edi, edi, 0x64
    xor ecx, ecx
    mov ax, word [0x217fce]
    sub esi, strict dword 0x19000
    sub edi, strict dword 0x19000
    test ax, ax
    jle short loc_5184b
loc_51817:
    movsx ebx, cx
    mov edx, edi
    mov eax, esi
    call 0x3b442
    test eax, eax
    je short loc_5183e
    mov eax, dword [ebp - 0x14]
    mov dword [eax], esi
    mov eax, dword [ebp - 0x18]
    mov dword [eax], edi
    mov eax, dword [ebp - 0x1c]
    mov word [eax], cx
    mov eax, 1
    jmp short loc_5185a
loc_5183e:
    mov dx, word [0x217fce]
    inc ecx
    cmp cx, dx
    jl short loc_51817
loc_5184b:
    mov ebx, dword [ebp - 0x10]
    inc ebx
    mov dword [ebp - 0x10], ebx
    cmp bx, 0x20
    jl short loc_517de
loc_51858:
    xor eax, eax
loc_5185a:
    lea esp, [ebp - 0xc]
    pop edi
    pop esi
    pop ecx
    pop ebp
    ret

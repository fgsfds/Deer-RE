bits 32
org 0x51864

%define SET_DEBUG_LOCATION 0x5ab32
%define PRINTF 0x5ac04
%define DELETE_SPRITE 0x40ecd
%define GET_ANGLE 0x3b4fc

find_new_spot:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    push edi
    sub esp, 0x10
    mov edi, eax
    xor edx, edx
    movsx ecx, ax
    mov dword [ebp - 0x20], edx
    mov dword [ebp - 0x24], edx
    xor edx, edx
    mov eax, ecx
    mov word [ebp - 0x18], dx
    mov edx, 0x3ff4
    call 0x513b8
    lea eax, [ecx*4]
    sub eax, ecx
    shl eax, 2
    sub eax, ecx
    mov ecx, 0x191368
    shl eax, 2
    add ecx, eax
    mov edx, 0x400c
    mov eax, ecx
    lea ebx, [ebp - 0x18]
    call 0x513e4
    lea edx, [ebp - 0x24]
    lea eax, [ebp - 0x20]
    mov dword [ebp - 0x1c], ecx
    call 0x517ac
    test eax, eax
    je near loc_519bb
    mov eax, dword [ebp - 0x1a]
    mov edx, 0x4024
    sar eax, 0x10
    call 0x514c0
    mov edx, dword [ebp - 0x1a]
    sar edx, 0x10
    lea eax, [edx*4]
    add eax, edx
    shl eax, 3
    mov edx, 0x403c
    add eax, strict dword 0x20a068
    call 0x514ec
    mov edx, dword [ebp - 0x1a]
    sar edx, 0x10
    lea eax, [edx*4]
    add eax, edx
    mov esi, 0x20a068
    shl eax, 3
    add esi, eax
    cmp esi, strict dword 0x7d0
    je short loc_51925
    cmp esi, strict dword 0x7d1
    jne short loc_5192c
loc_51925:
    xor eax, eax
    jmp near loc_519bb
loc_5192c:
    mov ax, word [ecx + 0xe]
    cmp ax, strict word 0x1351
    jb short loc_51948
    jbe short loc_51950
    cmp ax, strict word 0x1603
    jb short loc_51976
    jbe short loc_51950
    cmp ax, strict word 0x1a02
    je short loc_51950
    jmp short loc_51976
loc_51948:
    cmp ax, strict word 0x10a4
    je short loc_51963
    jmp short loc_51976
loc_51950:
    cmp word [esi + 0x24], 0
    je short loc_51976
    xor eax, eax
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_51963:
    cmp word [esi + 0x24], 0
    je short loc_51976
    xor eax, eax
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret
loc_51976:
    mov ecx, dword [ebp - 0x1a]
    mov ebx, dword [ebp - 0x24]
    mov edx, dword [ebp - 0x20]
    movsx edi, di
    sar ecx, 0x10
    mov eax, edi
    call 0x40b6d
    mov edx, dword [ebp - 0x1a]
    mov eax, edi
    sar edx, 0x10
    call 0x410f9
    mov eax, dword [ebp - 0x1c]
    cmp word [eax + 0xe], 0x10a4
    jne short loc_519ad
    mov dword [eax + 8], 0xfffb5000
    jmp short loc_519b6
loc_519ad:
    mov edx, dword [ebp - 0x1c]
    mov eax, dword [esi + 8]
    mov dword [edx + 8], eax
loc_519b6:
    mov eax, 1
loc_519bb:
    lea esp, [ebp - 0x14]
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

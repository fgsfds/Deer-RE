bits 32
org 0x88be3

%define loc_88bab 0x88bab

    push ebp
    mov ebp, esp
    test byte [0x22ee80], 1
    je near loc_88cee
    test byte [0xb806], 1
    sete al
    movzx eax, al
    test eax, eax
    jne near loc_88cee
    call loc_88bab
    cmp dword [ebp + 8], 6
    ja near loc_88cee
    mov eax, dword [ebp + 8]
    jmp dword [cs:eax*4 + 0x78bc7]
    mov eax, dword [0x22ee6c]
loc_88c27:
    sub eax, dword [0x22ee70]
    pop ebp
    ret 4
    mov eax, dword [0x22ee6c]
    sub eax, dword [0x22ee74]
    pop ebp
    ret 4
    call 0x8c373
    cmp eax, dword [0x22ee6c]
    jae short loc_88c60
    call 0x8c373
    mov edx, dword [0x22ee6c]
    sub edx, eax
    mov eax, edx
    pop ebp
    ret 4
loc_88c60:
    xor eax, eax
    pop ebp
    ret 4
    mov eax, dword [0x22ee6c]
    sub eax, dword [0x22ee78]
    pop ebp
    ret 4
    call 0x8c373
    cmp eax, dword [0x22ee6c]
    jae short loc_88c91
    call 0x8c373
    mov edx, dword [0x22ee6c]
    sub edx, eax
    jmp short loc_88c93
loc_88c91:
    xor edx, edx
loc_88c93:
    mov eax, dword [0x22ee6c]
    sub eax, dword [0x22ee74]
    cmp eax, edx
    jbe short loc_88cd1
    call 0x8c373
    cmp eax, dword [0x22ee6c]
    jae short loc_88cbe
    call 0x8c373
    mov edx, dword [0x22ee6c]
    sub edx, eax
    jmp short loc_88cc0
loc_88cbe:
    xor edx, edx
loc_88cc0:
    mov eax, dword [0x22ee6c]
    sub eax, dword [0x22ee74]
    sub eax, edx
    pop ebp
    ret 4
loc_88cd1:
    xor eax, eax
    pop ebp
    ret 4
    mov eax, dword [0x22ee78]
    cmp eax, dword [0x22ee70]
    ja near loc_88c27
    xor eax, eax
    pop ebp
    ret 4
loc_88cee:
    xor eax, eax
    pop ebp
    ret 4

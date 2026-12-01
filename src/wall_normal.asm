bits 32
org 0x51620

%define SET_DEBUG_LOCATION 0x5ab32
%define PRINTF 0x5ac04
%define DELETE_SPRITE 0x40ecd
%define GET_ANGLE 0x3b4fc

wall_normal:
    push ebp
    mov ebp, esp
    push ebx
    push ecx
    push edx
    push esi
    mov ebx, eax
    mov edx, 0x3f60
    cwde
    shl ebx, 5
    call 0x51470
    mov ecx, dword [ebx + 0x1be568]
    mov eax, dword [ebx + 0x1be56c]
    mov ebx, dword [ebx + 0x1be56e]
    sar ebx, 0x10
    shl ebx, 5
    mov edx, dword [ebx + 0x1be56c]
    mov esi, dword [ebx + 0x1be568]
    sub edx, eax
    mov eax, esi
    sub eax, ecx
    call GET_ANGLE
    add ah, 2
    and ah, 7
    lea esp, [ebp - 0x10]
    pop esi
    pop edx
    pop ecx
    pop ebx
    pop ebp
    ret

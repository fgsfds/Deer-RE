bits 32
org 0x81758

%define loc_81745 0x81745

loc_81758:
    push ebp
    mov ebp, esp
    mov ebx, dword [ebp + 8]
    mov edx, ebx
    mov eax, 0x856b
    jmp short loc_81745

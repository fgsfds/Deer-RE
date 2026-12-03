bits 32
org 0x75ec2

%define loc_75ebb 0x75ebb

    mov eax, dword [0xd3ec]
    xor edx, edx
    call 0x86aaa
    jmp short loc_75ebb

bits 32
org 0x6211f

%define loc_6211c 0x6211c
%define loc_620fa 0x620fa

    cmp byte [0xb890], 0
    je short loc_6211c
    cmp byte [0xb891], 1
    jne short loc_6211c
    test byte [0xb806], 2
    sete al
    movzx eax, al
    test eax, eax
    je short loc_6211c
    jmp short loc_620fa

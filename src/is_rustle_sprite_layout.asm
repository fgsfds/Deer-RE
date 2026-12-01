bits 32
org 0x522d6

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4
%define loc_5242e 0x5242e
%define loc_52442 0x52442
%define loc_52456 0x52456
%define loc_5246a 0x5246a
%define loc_524b0 0x524b0
%define loc_524c4 0x524c4
%define loc_524d8 0x524d8
%define loc_524ec 0x524ec
%define loc_52523 0x52523
%define loc_52534 0x52534
%define loc_52545 0x52545
%define loc_52556 0x52556

db 0x8b, 0xc0            ; mov eax, eax alignment

sound_dispatch:
    dd loc_5242e - 0x10000
    dd loc_52442 - 0x10000
    dd loc_52456 - 0x10000
    dd loc_5246a - 0x10000
    dd loc_524b0 - 0x10000
    dd loc_524c4 - 0x10000
    dd loc_524d8 - 0x10000
    dd loc_524ec - 0x10000
    dd loc_52523 - 0x10000
    dd loc_52534 - 0x10000
    dd loc_52545 - 0x10000
    dd loc_52556 - 0x10000

bits 32
org 0x52797

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4
%define loc_527d8 0x527d8
%define loc_527e7 0x527e7
%define loc_527f5 0x527f5
%define loc_52804 0x52804
%define loc_52899 0x52899
%define loc_528d4 0x528d4
%define loc_5290c 0x5290c
%define loc_52940 0x52940

nop

level_dispatch:
    dd loc_527d8 - 0x10000
    dd loc_527e7 - 0x10000
    dd loc_527f5 - 0x10000
    dd loc_52804 - 0x10000
    dd loc_52899 - 0x10000
    dd loc_528d4 - 0x10000
    dd loc_528d4 - 0x10000
    dd loc_5290c - 0x10000
    dd loc_52940 - 0x10000

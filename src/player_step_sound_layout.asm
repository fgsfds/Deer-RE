bits 32
org 0x52691

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4
%define loc_52725 0x52725
%define loc_5273f 0x5273f
%define loc_52759 0x52759
%define loc_52773 0x52773

lea eax, [byte eax + 0]

sound_variant_dispatch:
    dd loc_52725 - 0x10000
    dd loc_5273f - 0x10000
    dd loc_52759 - 0x10000
    dd loc_52773 - 0x10000

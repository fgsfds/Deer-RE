bits 32
org 0x5317a

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4
%define loc_531b3 0x531b3
%define loc_531d7 0x531d7
%define loc_531fb 0x531fb
%define loc_5321f 0x5321f
%define loc_53243 0x53243
%define loc_53263 0x53263

db 0x8b, 0xc0            ; mov eax, eax alignment

random_keep_dispatch:
    dd loc_531b3 - 0x10000
    dd loc_531d7 - 0x10000
    dd loc_531fb - 0x10000
    dd loc_5321f - 0x10000
    dd loc_53243 - 0x10000
    dd loc_53263 - 0x10000

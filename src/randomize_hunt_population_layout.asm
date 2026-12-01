bits 32
org 0x532c7

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4
%define loc_53480 0x53480
%define loc_53487 0x53487
%define loc_5348e 0x5348e
%define loc_53495 0x53495
%define loc_534cc 0x534cc
%define loc_534d3 0x534d3
%define loc_534da 0x534da
%define loc_534e1 0x534e1
%define loc_53518 0x53518
%define loc_5351f 0x5351f
%define loc_53526 0x53526
%define loc_5352d 0x5352d

nop

prelevel_dispatch:
    dd loc_53480 - 0x10000
    dd loc_53487 - 0x10000
    dd loc_53487 - 0x10000
    dd loc_5348e - 0x10000
    dd loc_53495 - 0x10000
    dd loc_534cc - 0x10000
    dd loc_534d3 - 0x10000
    dd loc_534d3 - 0x10000
    dd loc_534da - 0x10000
    dd loc_534e1 - 0x10000
    dd loc_53518 - 0x10000
    dd loc_5351f - 0x10000
    dd loc_5351f - 0x10000
    dd loc_53526 - 0x10000
    dd loc_5352d - 0x10000

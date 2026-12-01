bits 32
org 0x51aca

%define PRINT_NOTICE 0x5130c
%define LOG_NUMBER 0x51350
%define KRAND 0x46fa0
%define SOUND 0x2be24
%define XYZ_SOUND 0x2b7a4

db 0x8b, 0xc0            ; mov eax, eax alignment

player_made_sound:

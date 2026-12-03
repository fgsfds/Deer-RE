/*
 * Adapted from NBlood/Redneck-Rampage-RE dpmi.c, helpers.
 * Copyright (C) 1996, 2003 - 3D Realms Entertainment
 * Copyright (C) 2017-2019 Nuke.YKT
 * Original source: 1996 - Todd Replogle.
 * Prepared for public release: 03/21/2003 - Charlie Wiederhold, 3D Realms.
 *
 * This file is free software under the GNU General Public License,
 * version 2 or (at your option) any later version.
 * Distributed without any warranty, including MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See GPL-2.0.TXT for the license.
 *
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/dpmi.c
 */
union registers {
 struct {unsigned eax,ebx,ecx,edx,esi,edi,cflag;} x;
 struct {unsigned short ax,pad0,bx,pad1,cx,pad2,dx,pad3,si,pad4,di,pad5;unsigned cflag;} w;
};
struct segments {unsigned short es,cs,ss,ds,fs,gs;};
struct real_request {unsigned edi,esi,ebp,reserved,ebx,edx,ecx,eax;unsigned short flags,es,ds,fs,gs,ip,cs,sp,ss;};
typedef char request_size_check[sizeof(struct real_request)==50?1:-1];
void *fill_bytes(void *,int,unsigned);
#pragma aux fill_bytes modify exact [eax edx ebx]
void read_segments(struct segments *);
#pragma aux read_segments modify exact [eax]
unsigned short pointer_segment(void __far *);
#pragma aux pointer_segment = parm caller [eax dx] value [dx] modify exact [];
int int386(int,union registers *,union registers *);
#pragma aux int386 modify exact [eax ebx edx]
int int386x(int,union registers *,union registers *,struct segments *);
#pragma aux int386x modify exact [eax ebx ecx edx]
extern unsigned short cd_dos_offset,cd_dos_selector,cd_dos_segment;
extern int cd_available;
extern struct real_request cd_request;
extern unsigned char cd_drives[26];
extern const char cd_name[],cd_prompt1[],cd_prompt2[],cd_prompt3[],cd_prompt4[],cd_prompt_end[];
void cd_real_interrupt(short,struct real_request *);
#pragma aux cd_real_interrupt modify exact [eax edx]
void __far *cd_allocate_dos(short);
#pragma aux cd_allocate_dos modify exact [eax edx]
void cd_free_dos(void);
#pragma aux cd_free_dos modify exact [eax]
int detect_cdrom(void);
#pragma aux detect_cdrom modify exact [eax]
int is_cd_drive(unsigned short);
#pragma aux is_cd_drive modify exact [eax]
int enumerate_cd_drives(void);
#pragma aux enumerate_cd_drives modify exact [eax]
int find_cd_file(const char *);
#pragma aux find_cd_file modify exact [eax]
void get_drive(int *);
#pragma aux get_drive modify exact [eax]
void set_drive(int,int *);
#pragma aux set_drive modify exact [eax]
int __cdecl open_cd_file(const char *,int);
#pragma aux (__cdecl) open_cd_file modify exact [eax]
int close_cd_file(int);
#pragma aux close_cd_file modify exact [eax]
int key_available(void);
#pragma aux key_available modify exact [eax]
int read_key(void);
#pragma aux read_key modify exact [eax]
void flush_keys(void);
#pragma aux flush_keys modify exact [eax]
int __cdecl print_cd_text(const char *);
#pragma aux (__cdecl) print_cd_text modify exact [eax]
void __pascal enable_runtime_handler(unsigned);
#pragma aux (__pascal) enable_runtime_handler modify exact [eax ebx ecx edx]
void cd_error_handler(void);

typedef unsigned uint32;
void __pascal setup_file_call(uint32,uint32,uint32);
void __pascal enter_file_call(uint32);
unsigned char file_checks_enabled(void);
#pragma aux file_checks_enabled value [al] modify exact [eax ecx edx]
uint32 __pascal validate_file_argument(uint32,uint32,uint32);
void __pascal report_file_argument(uint32,uint32,uint32,uint32,uint32,uint32);
uint32 file_path_length(uint32);
#pragma aux file_path_length modify exact [eax ecx edx]
uint32 dispatch_file_call(uint32,uint32);
#pragma aux dispatch_file_call modify exact [eax ecx edx]
void leave_file_call(void);
#pragma aux leave_file_call modify exact [eax ecx edx]
extern uint32 file_argument_state;
uint32 cd_file_dispatch(uint32 first,uint32 second,uint32 third,uint32 fourth,uint32 fifth);
#pragma aux cd_file_dispatch parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
uint32 cd_file_dispatch(uint32 first,uint32 second,uint32 third,uint32 fourth,uint32 fifth) {
 uint32 result;setup_file_call(fourth,fifth,third);enter_file_call(0x17);
 if(file_checks_enabled() && validate_file_argument(second,file_argument_state,0)==0)
  report_file_argument(first,second,file_path_length(second)+1,4,0x8017,0);
 result=dispatch_file_call(first,second);leave_file_call();return result;
}

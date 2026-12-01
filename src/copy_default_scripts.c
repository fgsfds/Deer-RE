/*
 * Adapted from NBlood/Redneck-Rampage-RE gamedef1.c, vertical movement and script tokenization.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/gamedef1.c
 */

extern unsigned char error,warning,loadfromgrouponly;
extern short line_number,total_lines;
extern char *textptr,*last_used_text,buf[];
extern int last_used_size,groupfile,labelcnt,*scriptptr,script[];
extern int actorscrptr[4096];
extern unsigned char actortype[4096];
extern char script_copy_buffer[];
extern const char *defaultcons[3];
extern const char source_name[];
char parsecommand(void);
#pragma aux parsecommand modify exact [eax]
void passone(void);
#pragma aux passone modify exact [eax]
void copydefaultcons(void);
#pragma aux copydefaultcons modify exact [eax]
int kopen4load(const char *,int);
#pragma aux kopen4load modify exact [eax]
int kfilelength(int);
#pragma aux kfilelength modify exact [eax]
int kread(int,void *,int);
#pragma aux kread modify exact [eax ebx edx]
void kclose(int);
#pragma aux kclose modify exact [eax]
void gameexit(const char *);
#pragma aux gameexit modify exact [eax]
int puts(const char *);
#pragma aux puts modify exact [eax]
int SafeFileExists(const char *);
#pragma aux SafeFileExists modify exact [eax]
void KB_FlushKeyboardQueue(void);
#pragma aux KB_FlushKeyboardQueue modify exact [eax]
int KB_KeyWaiting(void);
#pragma aux KB_KeyWaiting modify exact [eax]
unsigned char KB_Getch(void);
#pragma aux KB_Getch modify exact [eax]
void * open_output(const char *,const char *);
#pragma aux open_output modify exact [eax ebx ecx edx]
int close_output(void *);
#pragma aux close_output modify exact [eax ebx ecx edx]
unsigned write_output(const void *,unsigned,unsigned,void *);
#pragma aux write_output modify exact [eax ebx ecx edx]
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
void __pascal sprintf_line(unsigned,unsigned);
#pragma aux (__pascal) sprintf_line modify exact [eax ebx ecx edx]
int __cdecl printf(const char *,...);
#pragma aux (__cdecl) printf modify exact [eax ebx ecx edx]
int __cdecl sprintf(char *,const char *,...);
#pragma aux (__cdecl) sprintf modify exact [eax]
extern const char text_2678[];
extern const char text_26a0[];
extern const char text_26a4[];
extern const char text_26c4[];
extern const char text_26f0[];
extern const char text_26f8[];
extern const char text_2710[];
extern const char text_2724[];
extern const char text_274c[];
extern const char text_2798[];
extern const char text_27d4[];
extern const char text_27f0[];
extern const char text_2800[];
extern const char text_2844[];
extern const char text_2880[];
extern const char text_289c[];
void copy_default_scripts(void) {
 long i,fs,fpi;void *fpo;
 for(i=0;i<3;i++) {
  fpi=kopen4load(defaultcons[i],1);
  debug_line((unsigned)source_name,0x5e8);fpo=open_output(defaultcons[i],text_26a0);
  if(fpi==0) {if(fpo==0) {debug_line((unsigned)source_name,0x5ec);close_output(fpo);}continue;}
  if(fpo==0) {if(fpi==0)kclose(fpi);continue;}
  fs=kfilelength(fpi);kread(fpi,script_copy_buffer,fs);
  debug_line((unsigned)source_name,0x5f8);write_output(script_copy_buffer,fs,1,fpo);
  kclose(fpi);debug_line((unsigned)source_name,0x5fb);close_output(fpo);
 }
}

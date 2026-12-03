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
void clearbuf();
#pragma aux clearbuf = "rep stosd" parm [edi] [ecx] [eax] modify exact [edi ecx];
void clearbufbyte();
#pragma aux clearbufbyte = "cmp ecx,4" "jae clear_dwords" "test cl,1" "jz clear_words" "stosb" "clear_words:" "shr ecx,1" "rep stosw" "jmp clear_done" "clear_dwords:" "test edi,1" "jz clear_aligned_word" "stosb" "dec ecx" "clear_aligned_word:" "test edi,2" "jz clear_aligned_dword" "stosw" "sub ecx,2" "clear_aligned_dword:" "mov ebx,ecx" "shr ecx,2" "rep stosd" "test bl,2" "jz clear_last_byte" "stosw" "clear_last_byte:" "test bl,1" "jz clear_done" "stosb" "clear_done:" parm [edi] [ecx] [eax] modify exact [eax ebx ecx edi];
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
void load_scripts(char *filenam,char *mptr) {
 int i;long fs,fp;
 if(!SafeFileExists(filenam) && loadfromgrouponly==0) {
  puts(text_26a4);puts(text_26c4);KB_FlushKeyboardQueue();while(KB_KeyWaiting());
  i=KB_Getch();if(i=='y'||i=='Y'){puts(text_26f0);copydefaultcons();}
 }
 fp=kopen4load(filenam,loadfromgrouponly);
 if(fp==0) {if(loadfromgrouponly==1)gameexit(text_26f8);loadfromgrouponly=1;return;}
 else {
  debug_line((unsigned)source_name,0x61f);printf(text_2710,filenam);
  fs=kfilelength(fp);last_used_text=textptr=mptr;last_used_size=fs;
  kread(fp,textptr,fs);kclose(fp);
 }
 textptr[fs-2]=0;clearbuf(actorscrptr,4096,0);clearbufbyte(actortype,4096,0);
 labelcnt=0;scriptptr=script+1;warning=0;error=0;line_number=1;total_lines=0;
 passone();script[0]=(int)scriptptr;
 if(warning|error){debug_line((unsigned)source_name,0x63a);printf(text_2724,warning,error);}
 if(error==0 && warning!=0) {
  if(groupfile!=-1 && loadfromgrouponly==0) {
   debug_line((unsigned)source_name,0x640);printf(text_274c,filenam);
   puts(text_2798);puts(text_27d4);KB_FlushKeyboardQueue();while(KB_KeyWaiting());
   i=KB_Getch();if(i=='y'||i=='Y'){loadfromgrouponly=1;puts(text_26f0);return;}
  }
 }
 if(error) {
  if(loadfromgrouponly) {
   sprintf_line((unsigned)source_name,0x654);sprintf(buf,text_27f0,filenam);gameexit(buf);
  }else {
   if(groupfile!=-1 && loadfromgrouponly==0) {
    debug_line((unsigned)source_name,0x65b);printf(text_2800,filenam);
    puts(text_2844);puts(text_2880);KB_FlushKeyboardQueue();while(!KB_KeyWaiting());
    i=KB_Getch();if(i=='y'||i=='Y'){puts(text_26f0);loadfromgrouponly=1;return;}
    else gameexit(text_289c);
   }
  }
 }else total_lines+=line_number;
}

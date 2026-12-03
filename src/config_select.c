/*
 * Adapted from NBlood/Redneck-Rampage-RE CONFIG.C, CONFIG_GetSetupFilename.
 * Copyright (C) 1996, 2003 - 3D Realms Entertainment
 * Copyright (C) 2017-2019 Nuke.YKT
 * Original source: 1996 - Todd Replogle.
 * Prepared for public release: 03/21/2003 - Charlie Wiederhold, 3D Realms.
 * GPL version 2 or (at your option) any later version; no warranty.
 * See GPL-2.0.TXT.
 * Reference revision: 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/CONFIG.C
 */
typedef unsigned char uint8;
typedef unsigned uint32;
extern char setupfilename[];
extern char **config_argv;
extern const char config_source[],config_default[],config_pattern[];
extern const char config_s_29c[],config_s_2c8[],config_s_2f4[],config_s_340[];
extern const char config_s_358[],config_s_360[],config_s_374[],config_s_378[],config_s_3b8[],config_s_3cc[],config_s_3d0[];
extern char config_stdout[];
char *config_copy(char *,const char *,uint32,const char *,uint32);
#pragma aux config_copy parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
uint8 config_check_parameter(const char *);
#pragma aux config_check_parameter value [al] modify exact [eax]
int config_compare(const char *,const char *);
#pragma aux config_compare modify exact [eax]
void __pascal config_set_source(const char *,uint32);
#pragma aux (__pascal) config_set_source modify exact [eax ebx ecx edx]
int __cdecl config_printf(const char *,...);
#pragma aux (__cdecl) config_printf modify exact [eax]
void config_flush_keys(void);
#pragma aux config_flush_keys modify exact []
void config_clear_keys(void);
#pragma aux config_clear_keys modify exact [eax]
uint32 config_clock(void);
#pragma aux config_clock modify exact [eax]
int config_flush(void *);
#pragma aux config_flush modify exact [eax]
int config_key_waiting(void);
#pragma aux config_key_waiting modify exact [eax]
uint8 config_get_key(void);
#pragma aux config_get_key value [al] modify exact [eax]
void config_free(void *);
#pragma aux config_free modify exact [eax]
unsigned strlen(const char *);
#pragma intrinsic(strlen)
void config_select(void);
#pragma aux config_select modify exact [eax]

void config_select(void) {
 char extension[10];char *src;char *filenames[20];int numfiles,i;
 config_copy(setupfilename,config_default,128,config_source,0x4a);
 src=setupfilename+strlen(setupfilename)-1;
 while(*src!='.') --src;
 config_copy(&extension[1],src,4,config_source,0x54);extension[0]='*';
 /* Deer omits the reference's DOS file enumeration. */
 numfiles=0;i=config_check_parameter(config_pattern);
 if(i!=0) config_copy(setupfilename,config_argv[i+1],128,config_source,0x6a);
 if(numfiles>1) {
  uint32 time,oldtime;int count;
  config_set_source(config_source,0x72);config_printf(config_s_29c);
  config_set_source(config_source,0x73);config_printf(config_s_2c8);
  config_set_source(config_source,0x74);config_printf(config_s_2f4);
  config_set_source(config_source,0x75);config_printf(config_s_340);
  for(i=0;i<numfiles;i++) {
   if(config_compare(filenames[i],config_default)) {config_set_source(config_source,0x7a);config_printf(config_s_358,'a'+(uint8)i,filenames[i]);}
   else {config_set_source(config_source,0x7e);config_printf(config_s_360,'a'+(uint8)i,filenames[i]);}
  }
  config_set_source(config_source,0x81);config_printf(config_s_374);
  config_set_source(config_source,0x82);config_printf(config_s_378,config_default);
  config_flush_keys();config_clear_keys();count=9;oldtime=config_clock();time=config_clock()+1000;
  while(config_clock()<time) {
   if(config_clock()>oldtime) {config_set_source(config_source,0x8c);config_printf(config_s_3b8,count);config_flush(config_stdout);oldtime=config_clock()+100;--count;}
   if(config_key_waiting()) {int ch=config_get_key();ch-='a';if(ch>=0 && ch<numfiles) {config_copy(setupfilename,filenames[ch],128,config_source,0x97);break;}}
  }
  config_set_source(config_source,0x9c);config_printf(config_s_3cc);
 }
 if(numfiles==1) config_copy(setupfilename,filenames[0],128,config_source,0x9f);
 config_set_source(config_source,0xa0);config_printf(config_s_3d0,setupfilename);
 i=config_clock()+75;while(config_clock()<(uint32)i) {}
 for(i=0;i<numfiles;i++) config_free(filenames[i]);
}

/*
 * Adapted from NBlood/Redneck-Rampage-RE ANIMLIB.C, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/ANIMLIB.C
 */
typedef unsigned char byte;
typedef unsigned short uint16;
struct file_header { unsigned id; uint16 maxLps,nLps; unsigned nRecords; char remainder[116]; };
struct page_descriptor { uint16 baseRecord,nRecords,nBytes; };
struct anim_state {
    uint16 framecount;struct file_header lpheader;struct page_descriptor LpArray[256];
    uint16 curlpnum;struct page_descriptor curlp;uint16 thepage[0x8000];byte imagebuffer[0x10000];
    byte *buffer;byte pal[768];int currentframe;
};
extern struct anim_state *anim;
extern int anim_started;
extern const char anim_error_format[],find_page_name[],load_page_name[],render_frame_name[],draw_frame_name[],num_frames_name[],draw_anim_name[],get_palette_name[],anim_source_name[];
void check_anim_started(const char *);
#pragma aux check_anim_started modify exact [eax]
uint16 find_page(uint16);
#pragma aux find_page modify exact [eax]
void load_page(uint16,uint16 *);
#pragma aux load_page modify exact [eax edx]
void play_run_skip_dump(char *,char *);
#pragma aux play_run_skip_dump modify exact [eax edx]
void render_frame(uint16,uint16 *);
#pragma aux render_frame modify exact [eax edx]
void draw_frame(uint16);
#pragma aux draw_frame modify exact [eax]
void *debug_copy(void *,const void *,unsigned,const char *,int,int);
#pragma aux debug_copy modify exact [eax ebx ecx edx]
void render_frame(uint16 framenumber,uint16 *pagepointer) {
    uint16 offset=0;uint16 i,destframe;byte *ppointer;
    check_anim_started(render_frame_name);destframe=framenumber-anim->curlp.baseRecord;
    for(i=0;i<destframe;i++) offset+=pagepointer[i];
    ppointer=(byte *)pagepointer;ppointer+=anim->curlp.nRecords*2+offset;
    if(ppointer[1]) ppointer+=4+(((uint16 *)ppointer)[1]+(((uint16 *)ppointer)[1]&1));else ppointer+=4;
    play_run_skip_dump((char *)ppointer,(char *)anim->imagebuffer);
}

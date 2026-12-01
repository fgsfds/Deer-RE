/*
 * Adapted from NBlood/Redneck-Rampage-RE premap.c, vscrn; PRAGMAS.H, scale.
 * Copyright (C) 1996, 2003 - 3D Realms Entertainment
 * Copyright (C) 2017-2019 Nuke.YKT
 * Original source: 1996 - Todd Replogle, Ken Silverman.
 * Prepared for public release: 03/21/2003 - Charlie Wiederhold, 3D Realms.
 *
 * This file is free software under the GNU General Public License,
 * version 2 or (at your option) any later version.
 * Distributed without any warranty, including MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See GPL-2.0.TXT for the license.
 *
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/premap.c
 */
struct view_settings { char prefix[343]; int cooperative,screen_size; char reserved[1168]; int multiplayer_mode; };
extern struct view_settings settings;
extern int screen_width,screen_height;
extern short connect_head,connect_next[16];
extern unsigned char redraw_page,redraw_status;
void flush_permanent_sprites(void);
#pragma aux flush_permanent_sprites modify exact [eax ebx ecx edx]
void set_view(int,int,int,int);
#pragma aux set_view parm [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
int scale_view(int,int,int);
#pragma aux scale_view = "imul edx" "idiv ecx" parm nomemory [eax] [edx] [ecx] value [eax] modify exact [eax edx];
int hold_ebx(int);
#pragma aux hold_ebx = parm nomemory [ebx] value [ebx] modify exact [];
int hold_esi(int);
#pragma aux hold_esi = parm nomemory [esi] value [esi] modify exact [];
void resize_view(void)
{
    int i,j,size,x1,x2,y1,y2,unknown;
    if (settings.screen_size<0) settings.screen_size=0;
    else if (settings.screen_size>63) settings.screen_size=64;
    if (settings.screen_size==0) flush_permanent_sprites();
    if (settings.screen_size==12) {
        size=(settings.screen_size-10)>0 ? settings.screen_size-10 : 0;
        unknown=0;
    } else {
        size=(settings.screen_size-8)>0 ? settings.screen_size-8 : 0;
    }
    if(settings.screen_size==12) x1=scale_view(unknown,screen_width,160);
    else x1=scale_view(size,screen_width,160);
    x2=screen_width-x1;
    if(settings.screen_size==12) y1=size=0;
    else y1=size;
    y2=200;
    if(settings.screen_size>0 && settings.cooperative!=1 && settings.multiplayer_mode>1) {
        j=0;
        for(i=connect_head;i>=0;i=connect_next[i])
            if(i>j)j=i;
        if(j>=1)y1+=8;
        if(j>=4)y1+=8;
        if(j>=8)y1+=8;
        if(j>=12)y1+=8;
    }
    if(settings.screen_size==8) y2-=size+34;
    else if(settings.screen_size>8)y2-=size+42;
    y1=scale_view(y1,screen_height,200);
    y2=scale_view(y2,screen_height,200);
    set_view(x1,y1,x2-1,y2-1);
    redraw_page=1;
    redraw_status=1;
}

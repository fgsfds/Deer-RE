/*
 * Adapted from NBlood/Redneck-Rampage-RE premap.c and DUKE3D.H, player and level helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/premap.c
 */
struct player { char prefix[1389]; char *palette; char tail[178]; };
extern struct player players[16];
struct settings { char prefix[347]; int screen_size; char gap[1112]; int recstat; char gap2[60]; int level_number,volume_number; };
extern struct settings settings;
extern int packed_player;
extern char palette[768],boardfilename[128],level_names[44][33];
extern short lastlevel;
extern const char user_map_text[],last_level_text[],last_level_name[],entering_text[],loading_text[];
void palette_to(int,int,int,int);
#pragma aux palette_to parm [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
void resize_view(void);
#pragma aux resize_view modify exact [eax]
void clear_view(int);
#pragma aux clear_view parm [eax] modify exact [eax]
void draw_load_screen(void);
#pragma aux draw_load_screen modify exact [eax]
void menu_text(int,int,int,int,const char *);
#pragma aux menu_text modify exact [eax ebx ecx edx]
void next_page(void);
#pragma aux next_page modify exact [eax ebx ecx edx]
void flush_keyboard(void);
#pragma aux flush_keyboard modify exact [eax]
void show_front_screens(void)
{
    int i,j;
    if(settings.recstat!=2) {
        players[packed_player>>16].palette=palette;
        for(j=0;j<63;j+=7) palette_to(0,0,0,j);
        i=settings.screen_size;settings.screen_size=0;
        resize_view();clear_view(0);draw_load_screen();
        if(boardfilename[0]!=0 && settings.level_number==7 && settings.volume_number==0) {
            menu_text(160,140,0,0,user_map_text);menu_text(160,160,0,0,boardfilename);
        } else if(lastlevel) {
            menu_text(160,140,0,0,last_level_text);menu_text(160,164,0,0,last_level_name);
        } else {
            menu_text(160,140,0,0,entering_text);
            menu_text(160,164,0,0,level_names[settings.volume_number*7+settings.level_number]);
        }
        next_page();
        for(j=63;j>0;j-=7) palette_to(0,0,0,j);
        flush_keyboard();settings.screen_size=i;
    } else {
        clear_view(0);players[packed_player>>16].palette=palette;
        palette_to(0,0,0,0);draw_load_screen();menu_text(160,155,0,0,loading_text);next_page();
    }
}

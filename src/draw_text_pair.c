/*
 * Adapted from NBlood/Redneck-Rampage-RE game1.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game1.c
 */
extern short tile_width[4096];
extern int screen_width,screen_height;
void rotate_sprite(int,int,int,short,short,char,unsigned char,unsigned char,int,int,int,int);
#pragma aux rotate_sprite modify exact [eax ebx ecx edx]
int draw_text(int x,int y,char *t,char shade)
{
    short ac,newx;char centre,*oldt;
    centre=(x==160);newx=0;oldt=t;
    if(centre) {
        while(*t) {
            if(*t==32) {newx+=5;t++;continue;}
            else ac=*t-'!'+514;
            if(ac<514 || ac>607) break;
            if(*t>='0' && *t<='9') newx+=8;
            else newx+=tile_width[ac]/2;
            t++;
        }
        t=oldt;x=160-(newx>>1);
    }
    while(*t) {
        if(*t==32) {x+=5;t++;continue;}
        
        else ac=*t-'!'+514;
        if(ac<514 || ac>607) break;
        rotate_sprite(x<<16,y<<16,32768L,0,ac,shade,0,26,0,0,screen_width-1,screen_height-1);
        if(*t>='0' && *t<='9') x+=8;
        else x+=tile_width[ac]/2;
        t++;
    }
    return x;
}

int draw_text_with_apostrophe(int x,int y,char *t,char shade)
{
    short ac,newx;char centre,*oldt;
    centre=(x==160);newx=0;oldt=t;
    if(centre) {
        while(*t) {
            if(*t==32) {newx+=5;t++;continue;}
            else ac=*t-'!'+514;
            if(ac<514 || ac>607) break;
            if(*t>='0' && *t<='9') newx+=8;
            else newx+=tile_width[ac]/2;
            t++;
        }
        t=oldt;x=160-(newx>>1);
    }
    while(*t) {
        if(*t==32) {x+=5;t++;continue;}
        else if(*t=='\'') ac='`'-'!'+514;
        else ac=*t-'!'+514;
        if(ac<514 || ac>607) break;
        rotate_sprite(x<<16,y<<16,32768L,0,ac,shade,shade,26,0,0,screen_width-1,screen_height-1);
        if(*t>='0' && *t<='9') x+=8;
        else x+=tile_width[ac]/2;
        t++;
    }
    return x;
}

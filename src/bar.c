/*
 * Adapted from NBlood/Redneck-Rampage-RE menus1.c, menu helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/menus1.c
 */
extern int screen_width,screen_height;
extern volatile char key_status[256];
extern short buttonstat;
extern int mouse_yaw;
void rotate_sprite(int,int,int,short,short,int,int,unsigned char,int,int,int,int);
#pragma aux rotate_sprite modify exact [eax ebx ecx edx]
/* Deer omits slider sounds; volatile keys retain reset/value ordering. */
void bar(int x,int y,short *p,short dainc,char damodify,short s, short pa)
{
    short xloc;
    char rev;

    if(dainc < 0) { dainc = -dainc; rev = 1; }
    else rev = 0;
    y-=2;

    if(damodify)
    {
        if(rev == 0)
        {
            if( key_status[107] || key_status[75] || ((buttonstat&1) && mouse_yaw < -256 ) ) // && onbar) )
            {
                key_status[107]=0;
                key_status[75]=0;

                *p -= dainc;
                if(*p < 0)
                    *p = 0;
                
            }
            if( key_status[108] || key_status[77] || ((buttonstat&1) && mouse_yaw > 256 ) )//&& onbar) )
            {
                key_status[108]=0;
                key_status[77]=0;

                *p += dainc;
                if(*p > 63)
                    *p = 63;
                
            }
        }
        else
        {
            if( key_status[108] || key_status[77] || ((buttonstat&1) && mouse_yaw > 256 ))//&& onbar ))
            {
                key_status[108]=0;
                key_status[77]=0;

                *p -= dainc;
                if(*p < 0)
                    *p = 0;
                
            }
            if( key_status[107] || key_status[75] || ((buttonstat&1) && mouse_yaw < -256 ))// && onbar) )
            {
                key_status[107]=0;
                key_status[75]=0;

                *p += dainc;
                if(*p > 64)
                    *p = 64;
                
            }
        }
    }

    xloc = *p;

    rotate_sprite( (x+32)<<16,(y-3)<<16,65536L,0,1674,s,pa,10,0,0,screen_width-1,screen_height-1);
    if(rev == 0)
        rotate_sprite( (x+xloc+1)<<16,(y+1)<<16,32768L,0,632-9,s,pa,10,0,0,screen_width-1,screen_height-1);
    else
        rotate_sprite( (x+(65-xloc) )<<16,(y+1)<<16,32768L,0,632-9,s,pa,10,0,0,screen_width-1,screen_height-1);
}


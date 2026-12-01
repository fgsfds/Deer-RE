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
extern short tile_width[9216];
extern int screen_width,screen_height;
extern volatile char key_status[256];
extern short buttonstat;

void rotate_sprite(int,int,int,int,int,int,int,int,int,int,int,int);
#pragma aux rotate_sprite modify exact [eax ebx ecx edx]
void menu_sound(int);
#pragma aux menu_sound modify exact [eax]
struct control_info {int dx,dy,dz,dyaw,dpitch,droll;};
extern struct control_info minfo;
extern int controller_type,mouse_present,mi,escape_held;
extern short probey,onbar,sh;
extern volatile int totalclock;
int get_mouse_sensitivity(void);
#pragma aux get_mouse_sensitivity modify exact [eax]
void get_control_input(struct control_info *);
#pragma aux get_control_input modify exact [eax]
/* Deer acts on Escape release and retains navigation feedback only. Four
 * guards retain clip-register choices and independent argument setup order.
 * The original call ABI passes promoted integer tile/shade/palette values. */
int probe(int x,int y,int i,int n, int t) {
    short centre, s;
    int escape_hit;
    s = 1+(get_mouse_sensitivity()>>4);
    if( controller_type == 1 && mouse_present ) {
        get_control_input( &minfo );
        mi += minfo.dz;
    }
    else minfo.dz = minfo.dyaw = 0;
    if( x == (320>>1) ) centre = 320>>2;
    else centre = 0;
    if(!buttonstat) {
        if( key_status[90] || key_status[72] || mi < -8192 ) {
            mi = 0;
            key_status[90]=0;
            key_status[72]=0;
            menu_sound(13);
            probey--;
            if(probey < 0) probey = n-1;
            minfo.dz = 0;
        }
        if( key_status[106] || key_status[80] || mi > 8192 ) {
            mi = 0;
            key_status[106]=0;
            key_status[80]=0;
            menu_sound(13);
            probey++;
            minfo.dz = 0;
        }
        if (t == 3) {
            if (key_status[107] || key_status[75]) {
                key_status[107]=0;
                key_status[75]=0;
                menu_sound(13);
                probey--;
                if(probey < 0) probey = n-1;
                minfo.dz = 0;
            }
            else if (key_status[108] || key_status[77]) {
                key_status[108]=0;
                key_status[77]=0;
                menu_sound(13);
                probey++;
                minfo.dz = 0;
            }
            else if (key_status[2]) {
                key_status[2]=0;
                menu_sound(13);
                probey = 0;
            }
            else if (key_status[3]) {
                key_status[3]=0;
                menu_sound(13);
                probey = 1;
            }
            else if (key_status[4]) {
                key_status[4]=0;
                menu_sound(13);
                probey = 2;
            }
            else if (key_status[5]) {
                key_status[5]=0;
                menu_sound(13);
                probey = 3;
            }
            else if (key_status[6]) {
                key_status[6]=0;
                menu_sound(13);
                probey = 4;
            }
            else if (key_status[7]) {
                key_status[7]=0;
                menu_sound(13);
                probey = 5;
            }
            else if (key_status[8]) {
                key_status[8]=0;
                menu_sound(13);
                probey = 6;
            }
            else if (key_status[9]) {
                key_status[9]=0;
                menu_sound(13);
                probey = 7;
            }
        }
    }
    if(probey >= n) probey = 0;
    if(centre) {
        rotate_sprite(((320>>1)+(centre>>1)+70)<<16,(y+(probey*i)-4)<<16,13107L,0,896+15-((15+(totalclock>>3))%16),sh,0,10,0,0,screen_width-1,screen_height-1);
        rotate_sprite(((320>>1)-(centre>>1)-70)<<16,(y+(probey*i)-4)<<16,13107L,0,896+((totalclock>>3)%16),sh,0,10,0,0,screen_width-1,screen_height-1);
    }
    else {
        switch (t) {
            case 1:
            case 2:
            rotate_sprite((x-tile_width[512]-4)<<16,(y+(probey*i)-4)<<16,13107L,0,896+(((totalclock>>3))%16),sh,0,10,0,0,screen_width-1,screen_height-1);
            break;
            case 3:
            break;
            default:
            rotate_sprite((x-tile_width[512]-4)<<16,(y+(probey*i)-4)<<16,6553L,0,896+(((totalclock>>3))%16),sh,0,10,0,0,screen_width-1,screen_height-1);
            break;
        }
    }
    if( key_status[104] || key_status[28] || ((buttonstat&1) && !onbar) ) {
        key_status[28]=0;
        key_status[104]=0;
        return(probey);
    }
    else {
        if(key_status[1]) {
            escape_held=1;
            escape_hit=0;
        }
        else if(escape_held) {
            escape_held=0;
            escape_hit=1;
        }
        else escape_hit=0;
        if(escape_hit == 1) {
            onbar = 0;
            return(-1);
        }
        else {
            if(onbar == 0) return(-probey-2);
            if ( key_status[107] || key_status[75] || ((buttonstat&1) && minfo.dyaw < -128 ) ) return(probey);
            else if ( key_status[108] || key_status[77] || ((buttonstat&1) && minfo.dyaw > 128 ) ) return(probey);
            else return(-probey-2);
        }
    }
}

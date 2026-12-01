/*
 * Adapted from NBlood/Redneck-Rampage-RE game2.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game2.c
 */
extern short input_length;
extern volatile char key_status[256];
extern volatile int totalclock;
int key_waiting(void);
#pragma aux key_waiting modify exact [eax]
unsigned char get_key(void);
#pragma aux get_key modify exact [eax]
int to_upper(int);
#pragma aux to_upper modify exact [eax]
int draw_text(int,int,char *,char);
#pragma aux draw_text modify exact [eax ebx ecx edx]
short x_si(short);
#pragma aux x_si = parm nomemory [si] value [si] modify exact [];
void clock_phase(int);
#pragma aux clock_phase = parm nomemory [eax] modify exact [];
/* Preserve keyboard state ordering and the original discarded clock phase.
 * The x_si and clock_phase ABI identities emit no instructions. */
short read_text_entry(short x,short y,char *t,short length,short color) {
    short ch,sc;
    x=x_si(x);
    while(key_waiting()) {
        sc=0;
        ch=get_key();
        if(ch==0) {
            sc=get_key();
            if(sc==104) return 1;
            continue;
        }
        else if(ch==8) {
            if(input_length>0) {
                input_length--;
                t[input_length]=0;
            }
        }
        else if(ch==13 || sc==104) {
            key_status[28]=0;
            key_status[104]=0;
            return 1;
        }
        else if(ch==27) {
            key_status[1]=0;
            return -1;
        }
        else if(ch>=32 && input_length<length && ch<127) {
            ch=to_upper(ch);
            t[input_length]=ch;
            t[input_length+1]=0;
            input_length++;
        }
    }
    if(color==999) return 0;
    if(color==998) {
        char b[41],i;
        for(i=0;i<input_length;i++) b[i]='*';
        b[i]=0;
        x=draw_text(x,y,b,color);
    }
    else x=draw_text(x,y,t,color);
    clock_phase(totalclock<<4);
    return 0;
}

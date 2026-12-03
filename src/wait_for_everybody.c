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
extern short numplayers;
extern int packed_head;
extern volatile int packed_player;
extern char packed_next[];
extern unsigned char player_ready[16];
extern unsigned char packbuf[576],tempbuf[2048];
extern unsigned char escape_pressed;
extern char waitabort;
void send_packet(int,void *,int);
#pragma aux send_packet parm [eax] [edx] [ebx] modify exact [eax ebx edx]
void get_packets(void);
#pragma aux get_packets modify exact [eax]
/* Empty memory barrier: emits no instructions. */
void state_barrier(void);
#pragma aux state_barrier = modify exact [];
void wait_for_everybody(void)
{
    int i;
    if(numplayers<2) return;
    waitabort=0;packbuf[0]=250;
    i=packed_head>>16;
    if(i>=0) do {
        if(i!=(packed_player>>16)) send_packet(i,packbuf,1);
        i=*(int *)(packed_next+i*2)>>16;
    } while(i>=0);
    player_ready[packed_player>>16]++;
    state_barrier();
    do {
        if(escape_pressed) { waitabort=1;return; }
        get_packets();
        i=packed_head>>16;
        if(i>=0) do {
            if(player_ready[i]<player_ready[packed_player>>16]) break;
            i=*(int *)(packed_next+i*2)>>16;
        } while(i>=0);
    } while(i>=0);
}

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
extern int packed_head,packed_player;
extern char packed_next[];
extern unsigned char player_ready[16],packbuf[576],tempbuf[2048];
extern unsigned char escape_pressed;
extern char waitabort;
void send_packet(int,void *,int);
#pragma aux send_packet parm [eax] [edx] [ebx] modify exact [eax ebx edx]
void get_packets(void);
#pragma aux get_packets modify exact [eax]
extern short connectpoint2[16];
extern volatile int checksume;
extern int totalclock;
/* Empty register identity: emits no instructions. */
int keep_ecx(int);
#pragma aux keep_ecx = parm nomemory [ecx] value [ecx] modify exact [];
char network_checksum(int sum)
{
    int i,delaytotalclock;
    delaytotalclock=keep_ecx(totalclock);
    *(volatile unsigned char *)tempbuf=9;
    tempbuf[1]=sum&255;tempbuf[2]=(sum&0xff00)>>8;
    tempbuf[3]=(sum&0xff0000)>>16;tempbuf[4]=(sum&0x7f000000)>>24;
    if(connectpoint2[packed_player>>16]<0) i=packed_head>>16;
    else i=*(int *)(packed_next+(packed_player>>16)*2)>>16;
    send_packet(i,tempbuf,5);
    checksume=-1;
    while(checksume==-1) if(totalclock>=delaytotalclock) { get_packets();delaytotalclock=totalclock+8; }
    return sum!=checksume;
}

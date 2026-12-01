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
extern int syncvaltail,syncvaltottail,bufferjitter,mymaxlag,otherminlag;
extern int movefifoplc,movefifosendplc,fakemovefifoplc,avgfvel,avgsvel,avgavel,avghorz,avgbits;
extern char syncstat;
extern int myminlag[16],movefifoend[16],syncvalhead[16];
/* Packed input records are ten bytes in Deer 1.06. */
extern char local_input[10],sync_input[160],input_fifo[40960];
extern short connecthead,connectpoint2[16];
void *memset(void *,int,unsigned);
#pragma intrinsic(memset)
void clear_fifo(void)
{
    short i;
    syncvaltail=0;syncvaltottail=0;syncstat=0;bufferjitter=1;
    otherminlag=0;mymaxlag=0;
    movefifoplc=movefifosendplc=fakemovefifoplc=0;
    avgfvel=avgsvel=avgavel=avghorz=avgbits=0;
    memset(myminlag,0,sizeof(myminlag));
    memset(local_input,0,sizeof(local_input));
    memset(sync_input,0,sizeof(sync_input));
    memset(input_fifo,0,sizeof(input_fifo));
    memset(movefifoend,0,sizeof(movefifoend));
    memset(syncvalhead,0,sizeof(syncvalhead));
    for(i=connecthead;i>=0;i=connectpoint2[i]) myminlag[i]=0;
}

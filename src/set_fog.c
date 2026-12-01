/*
 * Adapted from NBlood/Redneck-Rampage-RE fog.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/fog.c
 */
extern char *palookup[256],*saved_0,*saved_30,*saved_33,*saved_23,*saved_8;
extern char fog_initialized;
extern signed char fog_colors[26];
void make_lookup(int,char *,signed char,signed char,signed char,char);
#pragma aux make_lookup modify exact [eax ebx ecx edx]
void set_fog(short mode) {
    if(!fog_initialized) {
        short i;char table[768];fog_initialized=1;
        saved_0=palookup[0];saved_30=palookup[30];saved_33=palookup[33];saved_23=palookup[23];saved_8=palookup[8];
        for(i=0;i<256;i++) table[i]=i;
        make_lookup(50,table,fog_colors[8],fog_colors[9],fog_colors[10],1);
        make_lookup(51,table,fog_colors[8],fog_colors[9],fog_colors[10],1);
    }
    if(!mode) { palookup[0]=saved_0;palookup[30]=saved_30;palookup[33]=saved_33;palookup[23]=saved_23;palookup[8]=saved_8; }
    else if(mode==2) { palookup[0]=palookup[50];palookup[30]=palookup[51];palookup[33]=palookup[51];palookup[23]=palookup[51];palookup[8]=palookup[54]; }
}


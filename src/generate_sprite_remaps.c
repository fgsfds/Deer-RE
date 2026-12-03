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
extern const char lookup_name[],lookup_error[];
extern unsigned char load_from_group;
extern char tempbuf[2048],waterpal[768],slimepal[768],titlepal[768],drealms[768],endingpal[768],palette[768];
int open_game_file(const char *,int);
#pragma aux open_game_file parm [eax] [edx] modify exact [eax]
int read_game_file(int,void *,int);
#pragma aux read_game_file parm [eax] [edx] [ebx] modify exact [eax ebx edx]
void close_game_file(int);
#pragma aux close_game_file parm [eax] modify exact [eax]
void game_exit(const char *);
#pragma aux game_exit parm [eax] modify exact [eax]
void make_lookup(int,char *,signed char,signed char,signed char,char);
#pragma aux make_lookup modify exact [eax ebx ecx edx]
void generate_sprite_remaps(void)
{
    int j;
    int fp;
    signed char look_pos;
    short unk;
    const char *lookfn=lookup_name;
    unsigned char numl;
    char table[768];
    fp=open_game_file(lookfn,load_from_group);
    if(fp!=-1) read_game_file(fp,&numl,1);
    else game_exit(lookup_error);
    for(j=0;j<numl;j++) {
        read_game_file(fp,&look_pos,1);
        read_game_file(fp,tempbuf,256);
        make_lookup(look_pos,tempbuf,0,0,0,1);
        if(look_pos==8) make_lookup(54,tempbuf,32,32,32,1);
    }
    read_game_file(fp,waterpal,768);read_game_file(fp,slimepal,768);
    read_game_file(fp,titlepal,768);read_game_file(fp,drealms,768);read_game_file(fp,endingpal,768);
    palette[765]=palette[766]=palette[767]=0;
    slimepal[765]=slimepal[766]=slimepal[767]=0;
    waterpal[765]=waterpal[766]=waterpal[767]=0;
    close_game_file(fp);
    for(j=0;j<768;j++) table[j]=j;
    for(j=0;j<32;j++) table[j]=j+32;
    make_lookup(7,table,0,0,0,1);
    for(j=0;j<768;j++) table[j]=j;
    make_lookup(30,table,0,0,0,1);make_lookup(31,table,0,0,0,1);
    make_lookup(32,table,0,0,0,1);make_lookup(33,table,0,0,0,1);make_lookup(105,table,0,0,0,1);
    unk=63;
    for(j=64;j<80;j++) { unk--;table[j]=unk;table[j+16]=j-24; }
    table[80]=80;table[81]=81;
    for(j=0;j<32;j++) table[j]=j+32;
    make_lookup(34,table,0,0,0,1);
    for(j=0;j<768;j++) table[j]=j;
    for(j=0;j<16;j++) table[j]=j+129;
    for(j=16;j<32;j++) table[j]=j+192;
    make_lookup(35,table,0,0,0,1);
}


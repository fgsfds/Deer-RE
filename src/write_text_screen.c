/*
 * Adapted from NBlood/Redneck-Rampage-RE game6.c/game7.c, startup helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game7.c
 */

void print_character(int,int,int);
#pragma aux print_character = "rep stosw" parm [edi] [ecx] [eax] modify exact [ecx edi];
void write_text_screen(short x,short y,char *string,char attribute) {
 char character;short i,pos;
 pos=(y*80+x)<<1;i=0;
 while(string[i]!=0) {
  character=string[i];print_character(0xb8000+(int)pos,1,((int)attribute<<8)+(int)character);
  i++;pos+=2;
 }
}

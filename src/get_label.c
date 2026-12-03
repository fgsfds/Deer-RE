/*
 * Adapted from NBlood/Redneck-Rampage-RE gamedef1.c, vertical movement and script tokenization.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/gamedef1.c
 */
extern short line_number;
extern unsigned char character_class[];
extern char *text_cursor,*labels;
extern int label_count;
#define is_alnum(ch) (character_class[(unsigned char)((ch)+1)]&0xe0)
/* The verifier retains one register operand in the final terminator address. */
void get_label(void) {
    int i;
    while(is_alnum(*text_cursor)==0) {
        if(*text_cursor==10) line_number++;
        text_cursor++;
        if(*text_cursor==0) return;
    }
    i=0;
    while(1) {
        unsigned char sp,ch;
        ch=*text_cursor;
        if(ch==10) {
            line_number++;
            sp=1;
        }
        else if(ch==32 || ch==13) sp=1;
        else sp=0;
        if(sp) break;
        labels[(label_count<<6)+i++]=*(text_cursor++);
    }
    *(labels+(label_count<<6)+i)=0;
}

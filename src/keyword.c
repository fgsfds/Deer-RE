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
extern char *text_cursor,token_buffer[];
extern const char *con_keywords[];
unsigned char is_alt_token(unsigned char);
#pragma aux is_alt_token parm [eax] value [al] modify exact [eax]
int compare_text(const char *,const char *);
#pragma aux compare_text modify exact [eax]
int keyword(void) {
    int i;
    char *temptextptr;
    temptextptr=text_cursor;
    while(is_alt_token(*temptextptr)==0) {
        temptextptr++;
        if(*temptextptr==0) return 0;
    }
    i=0;
    while(is_alt_token(*temptextptr)) {
        token_buffer[i]=*(temptextptr++);
        i++;
    }
    token_buffer[i]=0;
    for(i=0;i<147;i++) if(compare_text(token_buffer,con_keywords[i])==0) return i;
    return -1;
}

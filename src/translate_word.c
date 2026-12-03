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
extern char *text_cursor,token_buffer[];
extern const char *con_keywords[];
extern int *script_cursor;
extern unsigned char script_error;
extern const char source_name[],word_error0[],word_error1[],word_error2[],word_error3[],word_error4[],word_error5[];
unsigned char is_alt_token(unsigned char);
#pragma aux is_alt_token parm [eax] value [al] modify exact [eax]
int compare_text(const char *,const char *);
#pragma aux compare_text modify exact [eax]
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
int __cdecl printf(const char *,...);
#pragma aux (__cdecl) printf modify exact [eax ebx ecx edx]
int translate_word(void) {
    int i,l;
    while(is_alt_token(*text_cursor)==0) {
        if(*text_cursor==10) line_number++;
        if(*text_cursor==0) return -1;
        text_cursor++;
    }
    l=0;
    while(is_alt_token(*(text_cursor+l))) {
        token_buffer[l]=text_cursor[l];
        l++;
    }
    token_buffer[l]=0;
    for(i=0;i<147;i++) {
        if(compare_text(token_buffer,con_keywords[i])==0) {
            *script_cursor=i;
            text_cursor+=l;
            script_cursor++;
            return i;
        }
    }
    text_cursor+=l;
    if(token_buffer[0]=='{' && token_buffer[1]!=0) {
        debug_line((unsigned)source_name,390);
        printf(word_error0,line_number,token_buffer+1);
    }
    else if(token_buffer[0]=='}' && token_buffer[1]!=0) {
        debug_line((unsigned)source_name,392);
        printf(word_error1,line_number,token_buffer+1);
    }
    else if(token_buffer[0]=='/' && token_buffer[1]=='/' && token_buffer[2]!=0) {
        debug_line((unsigned)source_name,394);
        printf(word_error2,line_number,token_buffer+2);
    }
    else if(token_buffer[0]=='/' && token_buffer[1]=='*' && token_buffer[2]!=0) {
        debug_line((unsigned)source_name,396);
        printf(word_error3,line_number,token_buffer+2);
    }
    else if(token_buffer[0]=='*' && token_buffer[1]=='/' && token_buffer[2]!=0) {
        debug_line((unsigned)source_name,398);
        printf(word_error4,line_number,token_buffer+2);
    }
    else {
        debug_line((unsigned)source_name,399);
        printf(word_error5,line_number,token_buffer);
    }
    script_error++;
    return -1;
}

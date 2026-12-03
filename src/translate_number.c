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
extern char *text_cursor,*labels,token_buffer[];
extern const char *con_keywords[];
extern int label_count,*label_codes,*script_cursor;
extern unsigned char script_error;
extern const char source_name[],keyword_error[],parameter_error[];
unsigned char is_alt_token(unsigned char);
#pragma aux is_alt_token parm [eax] value [al] modify exact [eax]
int compare_text(const char *,const char *);
#pragma aux compare_text modify exact [eax]
int parse_number(const char *);
#pragma aux parse_number modify exact [eax]
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
int __cdecl printf(const char *,...);
#pragma aux (__cdecl) printf modify exact [eax ebx ecx edx]
#define is_digit(ch) (character_class[(unsigned char)((ch)+1)]&0x20)
void translate_number(void) {
    long i,l;
    while(is_alt_token(*text_cursor)==0) {
        if(*text_cursor==10) line_number++;
        text_cursor++;
        if(*text_cursor==0) return;
    }
    l=0;
    while(is_alt_token(*(text_cursor+l))) {
        token_buffer[l]=text_cursor[l];
        l++;
    }
    token_buffer[l]=0;
    for(i=0;i<147;i++) if(compare_text(labels+(label_count<<6),con_keywords[i])==0) {
        script_error++;
        debug_line((unsigned)source_name,430);
        printf(keyword_error,line_number,labels+(label_count<<6));
        text_cursor+=l;
    }
    for(i=0;i<label_count;i++) if(compare_text(token_buffer,labels+(i<<6))==0) {
        *script_cursor=label_codes[i];
        script_cursor++;
        text_cursor+=l;
        return;
    }
    if(is_digit(*text_cursor)==0 && *text_cursor!='-') {
        debug_line((unsigned)source_name,448);
        printf(parameter_error,line_number,token_buffer);
        script_error++;
        text_cursor+=l;
        return;
    }
    *script_cursor=parse_number(text_cursor);
    script_cursor++;
    text_cursor+=l;
}

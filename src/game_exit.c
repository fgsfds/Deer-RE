/*
 * Adapted from NBlood/Redneck-Rampage-RE game2.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game2.c
 */
struct player {char prefix[0x238];int field_238,field_23c;char gap[0x2fc];unsigned char gm;char gap2[0x30];char *palette;char tail[0xb2];};
extern struct player players[16];
extern const char log_closing[],source_name[],exit_newline[],exit_format[],temp_file[],done_text[];
extern short numplayers,local_player;
extern char palette[];
extern int record_state,screen_mode,screen_width,screen_height;
extern void *demo_file;
extern unsigned char players_when_started,play_on_ten;
extern int coop;
void print_notice(const char *);
void close_log(void);
void wait_for_peers(void);
void uninit_multiplayer(void);
void close_demo_write(void);
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax]
int close_demo_read(void *);
void show_bonus(short);
int set_game_mode(int,int,int);
void show_two_screens(void);
void shutdown(void);
void shutdown_cdrom(void);
int __cdecl printf(const char *,...);
#pragma aux (__cdecl) printf modify exact [eax ebx ecx edx]
void uninit_group_file(void);
int unlink(const char *);
void exit(int);
void set_video_mode(int);
#pragma aux set_video_mode = "int 10h" parm [eax] modify exact [eax];
#pragma aux print_notice modify exact [eax]
#pragma aux close_log modify exact [eax]
#pragma aux wait_for_peers modify exact [eax]
#pragma aux uninit_multiplayer modify exact [eax]
#pragma aux close_demo_write modify exact [eax]
#pragma aux close_demo_read modify exact [eax]
#pragma aux show_bonus modify exact [eax]
#pragma aux set_game_mode modify exact [eax ebx edx]
#pragma aux show_two_screens modify exact [eax]
#pragma aux shutdown modify exact [eax]
#pragma aux shutdown_cdrom modify exact [eax]
#pragma aux uninit_group_file modify exact [eax]
#pragma aux unlink modify exact [eax]
#pragma aux exit modify exact [eax]
/* The volatile error-text read preserves the original direct memory test. */
void game_exit(char *t) {
    print_notice(log_closing);
    close_log();
    if(*t) players[local_player].palette=palette;
    if(numplayers>1) {
        wait_for_peers();
        uninit_multiplayer();
    }
    if(record_state==1) close_demo_write();
    else if(record_state==2) {
        debug_line((unsigned)source_name,0x18d);
        close_demo_read(demo_file);
    }
    if(players_when_started>1 && coop!=1 && *t==' ') {
        show_bonus(1);
        set_game_mode(screen_mode,screen_width,screen_height);
    }
    if(*t && t[1]!='V' && t[1]!='Y' && !play_on_ten) show_two_screens();
    shutdown();
    set_video_mode(3);
    if(numplayers<2) shutdown_cdrom();
    if(*t && !play_on_ten) {
        debug_line((unsigned)source_name,0x1a3);
        printf(exit_newline);
        if(*(volatile char *)t!=' ') {
            debug_line((unsigned)source_name,0x1a5);
            printf(exit_format,t);
        }
    }
    uninit_group_file();
    unlink(temp_file);
    debug_line((unsigned)source_name,0x1ae);
    printf(done_text);
    exit(0);
}

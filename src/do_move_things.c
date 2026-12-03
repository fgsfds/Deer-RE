/*
 * Adapted from NBlood/Redneck-Rampage-RE game9.c, simulation and control helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game9.c
 */
struct input { signed char avel,horz;short fvel,svel;unsigned bits; };
struct player { char gap0[0x214];int posx,posy,posz,horiz;char gap224[0x70];short ang;char gap296[0x62];short i;char tail[0x329]; };
extern struct player players[16];
extern struct input sync[16],input_fifo[256][16];
extern short connecthead,connectpoint2[16],myconnectindex,numplayers,view_player;
extern char multiflag,multiwhat,multipos;
extern signed char multiwho;
extern int lockclock,show_shareware,move_fifo_plc,multimode,record_state,level_number;
extern char rts_playing,pub,pus,every_other_time,networkmode;
extern short camera_sprite,user_quote_time,pause_on,global_random;
extern char quote_text[192][64],user_name[16][32],packet_buf[],syncval[16][256];
extern char *user_quote;
extern int syncvalhead[16];
extern unsigned random_seed;
extern const char source_name[],save_name[],saved_message[],quit_message[],player_quit_format[],host_quit_message[];
void update_target_clock(void);
#pragma aux update_target_clock modify exact [eax]
void save_player(signed char);
#pragma aux save_player modify exact [eax]
int load_player(signed char);
#pragma aux load_player modify exact [eax]
void copy_quote(char *,const char *,int,const char *,int);
#pragma aux copy_quote modify exact [eax ebx ecx edx]
void concat_quote(char *,const char *,const char *,int,int);
#pragma aux concat_quote modify exact [eax ebx ecx edx]
void set_player_quote(short,struct player *);
#pragma aux set_player_quote modify exact [eax]
void update_interpolations(void);
#pragma aux update_interpolations modify exact [eax]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
void close_demo_write(void);
#pragma aux close_demo_write modify exact [eax]
void resize_view(void);
#pragma aux resize_view modify exact [eax]
void __pascal debug_location(unsigned,unsigned);
#pragma aux (__pascal) debug_location modify exact [eax ebx ecx edx]
int __cdecl sprintf(char *,const char *,...);
#pragma aux (__cdecl) sprintf modify exact [eax ebx ecx edx]
void quick_kill(struct player *);
#pragma aux quick_kill modify exact [eax]
int delete_sprite(int);
#pragma aux delete_sprite modify exact [eax]
void record(void);
#pragma aux record modify exact [eax]
int krand(void);
#pragma aux krand modify exact [eax]
void move_dummy_players(void);
#pragma aux move_dummy_players modify exact [eax]
void process_input(short);
#pragma aux process_input modify exact [eax]
void move_cyclers(void);
#pragma aux move_cyclers modify exact [eax]
void move_weapons(void);
#pragma aux move_weapons modify exact [eax]
void move_players(void);
#pragma aux move_players modify exact [eax]
void move_fallers(void);
#pragma aux move_fallers modify exact [eax]
void move_actors(void);
#pragma aux move_actors modify exact [eax]
void hunt_update_56ea8(void);
#pragma aux hunt_update_56ea8 modify exact [eax]
void hunt_update_581ec(void);
#pragma aux hunt_update_581ec modify exact [eax]
void move_arrows(void);
#pragma aux move_arrows modify exact [eax]
void hunt_update_59638(void);
#pragma aux hunt_update_59638 modify exact [eax]
void ambient_loop_poll(int);
#pragma aux ambient_loop_poll modify exact [eax]
void hunt_update_5524c(void);
#pragma aux hunt_update_5524c modify exact [eax]
void do_animations(void);
#pragma aux do_animations modify exact [eax]
void correct_predicted_movement(void);
#pragma aux correct_predicted_movement modify exact [eax]
void pan_3d_sound(void);
#pragma aux pan_3d_sound modify exact [eax]
void ambient_loop(void);
#pragma aux ambient_loop modify exact [eax]
/* Ken Silverman copy kernel; see BUILDLIC.TXT and upstream PRAGMAS.H.
 * This void interface preserves EAX, which the kernel does not modify. */
void copy_bytes();
#pragma aux copy_bytes =  "cmp ecx,4" "jae copy_dwords"  "test cl,1" "jz copy_words" "movsb"  "copy_words:" "shr ecx,1" "rep movsw" "jmp copy_done"  "copy_dwords:" "test edi,1" "jz copy_aligned_word" "movsb" "dec ecx"  "copy_aligned_word:" "test edi,2" "jz copy_aligned_dword" "movsw" "sub ecx,2"  "copy_aligned_dword:" "mov ebx,ecx" "shr ecx,2" "rep movsd"  "test bl,2" "jz copy_last_byte" "movsw"  "copy_last_byte:" "test bl,1" "jz copy_done" "movsb" "copy_done:"  parm [esi] [edi] [ecx] modify exact [ebx ecx esi edi];
/* Preserve the original index lifetimes without emitting instructions. */
int index_dx(int);
#pragma aux index_dx = parm nomemory [edx] value [edx] modify exact [];
int index_di(int);
#pragma aux index_di = parm nomemory [edi] value [edi] modify exact [];
char do_move_things(void) {
    short i,j;
    char ch;
    update_target_clock();
    for(i=connecthead;i>=0;i=connectpoint2[i]) if(sync[i].bits&(1<<17)) {
        multiflag=2;
        multiwhat=(sync[i].bits>>18)&1;
        multipos=(sync[i].bits>>19)&15;
        multiwho=i;
        if(multiwhat) {
            save_player(multipos);
            multiflag=0;
            if(multiwho!=myconnectindex) {
                copy_quote(quote_text[122],user_name[multiwho],4,source_name,60);
                concat_quote(quote_text[122],save_name,source_name,61,4);
                set_player_quote(122,&players[myconnectindex]);
            }
            else {
                copy_quote(quote_text[122],saved_message,4,source_name,66);
                set_player_quote(122,&players[index_dx(myconnectindex)]);
            }
            break;
        }
        else {
            load_player(multipos);
            multiflag=0;
            return 1;
        }
    }
    camera_sprite=-1;
    lockclock+=4;
    if(rts_playing>0) rts_playing--;
    if(user_quote_time>0) user_quote_time--;
    if(show_shareware>0) {
        show_shareware--;
        if(show_shareware==0) {
            pus=1;
            pub=1;
        }
    }
    every_other_time^=1;
    for(i=connecthead;i>=0;) {
        int input_index=index_dx(i);
        copy_bytes(&input_fifo[move_fifo_plc&255][input_index],&sync[input_index],sizeof(struct input));
        i=connectpoint2[input_index];
    }
    move_fifo_plc++;
    update_interpolations();
    j=-1;
    for(i=connecthead;i>=0;i=connectpoint2[i]) {
        if((sync[i].bits&(1<<26))==0) {
            j=i;
            continue;
        }
        if(i==myconnectindex) game_exit(quit_message);
        if(view_player==i) {
            view_player=connectpoint2[i];
            if(view_player<0) view_player=connecthead;
        }
        if(i==connecthead) connecthead=connectpoint2[connecthead];
        else connectpoint2[j]=connectpoint2[i];
        numplayers--;
        multimode--;
        close_demo_write();
        pub=1;
        pus=1;
        resize_view();
        debug_location((unsigned)source_name,129);
         {
            int player_index=index_di(i);
            sprintf(packet_buf,player_quit_format,user_name[player_index]);
            quick_kill(&players[player_index]);
            delete_sprite(players[player_index].i);
        }
        user_quote=packet_buf;
        user_quote_time=160;
        if(j<0 && networkmode==0) game_exit(host_quit_message);
    }
    if(numplayers>=2 && (move_fifo_plc&7)==7) {
        ch=(char)(random_seed&255);
        for(i=connecthead;i>=0;) {
            int checksum_player=index_di(i);
            ch+=(players[checksum_player].posx+players[checksum_player].posy+players[checksum_player].posz+players[checksum_player].ang+players[checksum_player].horiz)&255;
            i=connectpoint2[checksum_player];
        }
        syncval[myconnectindex][syncvalhead[myconnectindex]&255]=ch;
        syncvalhead[myconnectindex]++;
    }
    if(record_state==1) record();
    if(pause_on==0) {
        global_random=krand();
        move_dummy_players();
    }
    for(i=connecthead;i>=0;i=connectpoint2[i]) if(pause_on==0) process_input(i);
    if(pause_on==0) {
        move_cyclers();
        move_weapons();
        move_players();
        move_fallers();
        move_actors();
        hunt_update_56ea8();
        hunt_update_581ec();
        move_arrows();
        hunt_update_59638();
        ambient_loop_poll(level_number);
        hunt_update_5524c();
        do_animations();
    }
    correct_predicted_movement();
    if(every_other_time==1) {
        pan_3d_sound();
        ambient_loop();
    }
    return 0;
}

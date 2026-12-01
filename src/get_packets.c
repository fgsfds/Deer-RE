/*
 * Adapted from NBlood/Redneck-Rampage-RE game1.c, packet handling.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game1.c
 */
struct input {signed char avel,horz;short fvel,svel;unsigned bits;};
extern char ready2send;
extern volatile int totalclock;
extern volatile char escape_pressed;
extern short numplayers,local_player,connecthead,connect_next[16];
extern unsigned char packet_buffer[576],player_quit[16],moves_per_packet,player_ready[16];
extern char received_quote[80],board_filename[128];
extern char *user_quote;
extern short quote_time;
extern char pub,pus;
extern int move_fifo_end[16],other_min_lag,sync_head[16];
extern char sync_values[16][256];
extern int move_fifo_plc,move_fifo_send_plc,fake_move_fifo_plc,sync_total_tail;
extern struct input input_fifo[256][16];
extern const char source_name[],version_error[],packet_length_warning[],quit_message[];
void get_packets(void);
#pragma aux get_packets modify exact [eax]
short get_packet(short *,unsigned char *);
#pragma aux get_packet modify exact [eax]
void send_packet(int,unsigned char *,int);
#pragma aux send_packet modify exact [eax ebx edx]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
void reset_weapons(short);
#pragma aux reset_weapons modify exact [eax]
void reset_inventory(short);
#pragma aux reset_inventory modify exact [eax]
void new_game(char,char,char);
#pragma aux new_game modify exact [eax]
void enter_level(char);
#pragma aux enter_level modify exact [eax]
char *debug_copy(char *,const unsigned char *,unsigned,const char *,int);
#pragma aux debug_copy modify exact [eax ebx ecx edx]
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
int __cdecl printf(const char *,...);
#pragma aux (__cdecl) printf modify exact [eax ebx ecx edx]
void copy_bytes();
#pragma aux copy_bytes =  "cmp ecx,4" "jae copy_dwords"  "test cl,1" "jz copy_words" "movsb"  "copy_words:" "shr ecx,1" "rep movsw" "jmp copy_done"  "copy_dwords:" "test edi,1" "jz copy_aligned_word" "movsb" "dec ecx"  "copy_aligned_word:" "test edi,2" "jz copy_aligned_dword" "movsw" "sub ecx,2"  "copy_aligned_dword:" "mov ebx,ecx" "shr ecx,2" "rep movsd"  "test bl,2" "jz copy_last_byte" "movsw"  "copy_last_byte:" "test bl,1" "jz copy_done" "movsb" "copy_done:"  parm [esi] [edi] [ecx] modify exact [eax ebx ecx esi edi];
struct user_defs
{
    char god,warp_on,cashman,eog,showallmap;
    char show_help,scrollmode,clipping;
    char user_name[16][32];
    char user_pals[16];
    char ridecule[10][40];
    char savegame[10][22];
    char pwlockout[128],rtsname[128];
    char overhead_on,last_overhead,showweapons;

    short pause_on,from_bonus;
    short camerasprite,last_camsprite;
    short last_level,secretlevel;

    long const_visibility,uw_framerate;
    long camera_time,folfvel,folavel,folx,foly,fola;
    long reccnt;

    int entered_name,screen_tilting,shadows,fta_on,executions,auto_run;
    int coords,tickrate,m_coop,coop,screen_size,lockout,crosshair;
    int wchoice[16][17],playerai;

    int respawn_monsters,respawn_items,respawn_inventory,recstat,monsters_off,brightness;
    int m_respawn_items,m_respawn_monsters,m_respawn_inventory,m_recstat,m_monsters_off,detail;
    int m_ffire,ffire,m_player_skill,m_level_number,m_volume_number,multimode;
    int player_skill,level_number,volume_number,m_marker,marker,mouseflip;

};
extern struct user_defs ud;
/* Discarded preceding C context: retain Watcom /or's original short
 * branches into the shared restore. The binder removes all 140 bytes and
 * 12 prefix relocations; this is not a second linked quit_wait function.
 */
void quit_wait(void)
{
     long i, j, oldtotalclock;

     ready2send = 0;

     for(j=0;j<8;j++)
     {
          oldtotalclock = totalclock;

          while (totalclock < oldtotalclock+4)
              get_packets();

          if(escape_pressed) return;

          packet_buffer[0] = 127;
          for(i=connecthead;i>=0;i=connect_next[i])
                if (i != local_player)
                     send_packet(i,packet_buffer,1);
     }
}


/* Decode master, slave and peer input deltas, new-game/user-map settings,
 * quotes, names, weapon preferences and readiness/quit messages.
 * Explicitly counted frame rewrites retain the original slot permutation.
 * Narrow guards preserve equivalent setup/store order and register choices.
 */
void get_packets(void)
{
    long i, j, k, l;
    short other, packet_length;
    struct input *osyn, *nsyn;

    if (numplayers < 2) return;
    while ((packet_length = get_packet(&other,packet_buffer)) > 0)
    {
        switch(packet_buffer[0])
        {
            case 0:  //[0] (receive master sync buffer)
                j = 1;

                if ((move_fifo_end[other]&(32-1)) == 0)
                    for(i=connect_next[connecthead];i>=0;i=connect_next[i])
                    {
                        if (player_quit[i] == 0) continue;
                        if (i == local_player)
                            other_min_lag = (long)((signed char)packet_buffer[j]);
                        j++;
                    }

                osyn = (struct input *)&input_fifo[(move_fifo_end[connecthead]-1)&(256-1)][0];
                nsyn = (struct input *)&input_fifo[(move_fifo_end[connecthead])&(256-1)][0];

                k = j;
                for(i=connecthead;i>=0;i=connect_next[i])
                    j += player_quit[i];
                for(i=connecthead;i>=0;i=connect_next[i])
                {
                    if (player_quit[i] == 0) continue;

                    l = packet_buffer[k++];
                    if (i == local_player)
                        { j += ((l&1)<<1)+(l&2)+((l&4)>>2)+((l&8)>>3)+((l&16)>>4)+((l&32)>>5)+((l&64)>>6)+((l&128)>>7); continue; }

                    copy_bytes(&osyn[i],&nsyn[i],sizeof(struct input));
                    if (l&1)   nsyn[i].fvel = packet_buffer[j]+((short)packet_buffer[j+1]<<8), j += 2;
                    if (l&2)   nsyn[i].svel = packet_buffer[j]+((short)packet_buffer[j+1]<<8), j += 2;
                    if (l&4)   nsyn[i].avel = (signed char)packet_buffer[j++];
                    if (l&8)   nsyn[i].bits = ((nsyn[i].bits&0xffffff00)|((long)packet_buffer[j++]));
                    if (l&16)  nsyn[i].bits = ((nsyn[i].bits&0xffff00ff)|((long)packet_buffer[j++])<<8);
                    if (l&32)  nsyn[i].bits = ((nsyn[i].bits&0xff00ffff)|((long)packet_buffer[j++])<<16);
                    if (l&64)  nsyn[i].bits = ((nsyn[i].bits&0x00ffffff)|((long)packet_buffer[j++])<<24);
                    if (l&128) nsyn[i].horz = (signed char)packet_buffer[j++];

                    if (nsyn[i].bits&(1<<26)) player_quit[i] = 0;
                    move_fifo_end[i]++;
                }

                while (j != packet_length)
                {
                    for(i=connecthead;i>=0;i=connect_next[i])
                        if(i != local_player)
                    {
                        sync_values[i][sync_head[i]&(256-1)] = packet_buffer[j];
                        sync_head[i]++;
                    }
                    j++;
                }

                for(i=connecthead;i>=0;i=connect_next[i])
                    if (i != local_player)
                        for(j=1;j<moves_per_packet;j++)
                        {
                            copy_bytes(&nsyn[i],&input_fifo[move_fifo_end[i]&(256-1)][i],sizeof(struct input));
                            move_fifo_end[i]++;
                        }

                 move_fifo_send_plc += moves_per_packet;

                break;
            case 1:  //[1] (receive slave sync buffer)
                j = 2; k = packet_buffer[1];

                osyn = (struct input *)&input_fifo[(move_fifo_end[other]-1)&(256-1)][0];
                nsyn = (struct input *)&input_fifo[(move_fifo_end[other])&(256-1)][0];

                copy_bytes(&osyn[other],&nsyn[other],sizeof(struct input));
                if (k&1)   nsyn[other].fvel = packet_buffer[j]+((short)packet_buffer[j+1]<<8), j += 2;
                if (k&2)   nsyn[other].svel = packet_buffer[j]+((short)packet_buffer[j+1]<<8), j += 2;
                if (k&4)   nsyn[other].avel = (signed char)packet_buffer[j++];
                if (k&8)   nsyn[other].bits = ((nsyn[other].bits&0xffffff00)|((long)packet_buffer[j++]));
                if (k&16)  nsyn[other].bits = ((nsyn[other].bits&0xffff00ff)|((long)packet_buffer[j++])<<8);
                if (k&32)  nsyn[other].bits = ((nsyn[other].bits&0xff00ffff)|((long)packet_buffer[j++])<<16);
                if (k&64)  nsyn[other].bits = ((nsyn[other].bits&0x00ffffff)|((long)packet_buffer[j++])<<24);
                if (k&128) nsyn[other].horz = (signed char)packet_buffer[j++];
                move_fifo_end[other]++;

                while (j != packet_length)
                {
                    sync_values[other][sync_head[other]&(256-1)] = packet_buffer[j++];
                    sync_head[other]++;
                }

                for(i=1;i<moves_per_packet;i++)
                {
                    copy_bytes(&nsyn[other],&input_fifo[move_fifo_end[other]&(256-1)][other],sizeof(struct input));
                    move_fifo_end[other]++;
                }

                break;

            case 4:
                debug_copy(received_quote,packet_buffer+1,80,source_name,0x1d0);

                received_quote[packet_length-1] = 0;
                user_quote = received_quote;
                quote_time = 160;



                pus = 1;
                pub = 1;

                break;

            case 5:
                ud.m_level_number = ud.level_number = packet_buffer[1];
                ud.m_volume_number = ud.volume_number = packet_buffer[2];
                ud.m_player_skill = ud.player_skill = packet_buffer[3];
                ud.m_monsters_off = ud.monsters_off = packet_buffer[4];
                ud.m_respawn_monsters = ud.respawn_monsters = packet_buffer[5];
                ud.m_respawn_items = ud.respawn_items = packet_buffer[6];
                ud.m_respawn_inventory = ud.respawn_inventory = packet_buffer[7];
                ud.m_coop = packet_buffer[8];
                ud.m_marker = ud.marker = packet_buffer[9];
                ud.m_ffire = ud.ffire = packet_buffer[10];

                for(i=connecthead;i>=0;i=connect_next[i])
                {
                    reset_weapons(i);
                    reset_inventory(i);
                }

                new_game(ud.volume_number,ud.level_number,ud.player_skill);
                ud.coop = ud.m_coop;

                enter_level(4);

                break;
            case 6:
                if (packet_buffer[1] != 108)
                    game_exit(version_error);
                for (i=2;packet_buffer[i];i++)
                    ud.user_name[other][i-2] = packet_buffer[i];
                ud.user_name[other][i-2] = 0;
                break;
            case 9:
                for (i=1;i<packet_length;i++)
                    ud.wchoice[other][i-1] = packet_buffer[i];
                break;
            case 7: break;
            case 8:
                ud.m_level_number = ud.level_number = packet_buffer[1];
                ud.m_volume_number = ud.volume_number = packet_buffer[2];
                ud.m_player_skill = ud.player_skill = packet_buffer[3];
                ud.m_monsters_off = ud.monsters_off = packet_buffer[4];
                ud.m_respawn_monsters = ud.respawn_monsters = packet_buffer[5];
                ud.m_respawn_items = ud.respawn_items = packet_buffer[6];
                ud.m_respawn_inventory = ud.respawn_inventory = packet_buffer[7];
                ud.m_coop = ud.coop = packet_buffer[8];
                ud.m_marker = ud.marker = packet_buffer[9];
                ud.m_ffire = ud.ffire = packet_buffer[10];

                copy_bytes(packet_buffer+10,board_filename,packet_length-11);
                board_filename[packet_length-11] = 0;

                for(i=connecthead;i>=0;i=connect_next[i])
                {
                    reset_weapons(i);
                    reset_inventory(i);
                }

                new_game(ud.volume_number,ud.level_number,ud.player_skill);
                enter_level(4);
                break;

            case 16:
                move_fifo_end[other] = move_fifo_plc = move_fifo_send_plc = fake_move_fifo_plc = 0;
                sync_head[other] = sync_total_tail = 0L;
            case 17:
                j = 1;

                if ((move_fifo_end[other]&(32-1)) == 0)
                    if (other == connecthead)
                        for(i=connect_next[connecthead];i>=0;i=connect_next[i])
                        {
                            if (i == local_player)
                                other_min_lag = (long)((signed char)packet_buffer[j]);
                            j++;
                        }

                osyn = (struct input *)&input_fifo[(move_fifo_end[other]-1)&(256-1)][0];
                nsyn = (struct input *)&input_fifo[(move_fifo_end[other])&(256-1)][0];

                copy_bytes(&osyn[other],&nsyn[other],sizeof(struct input));
                k = packet_buffer[j++];
                if (k&1)   nsyn[other].fvel = packet_buffer[j]+((short)packet_buffer[j+1]<<8), j += 2;
                if (k&2)   nsyn[other].svel = packet_buffer[j]+((short)packet_buffer[j+1]<<8), j += 2;
                if (k&4)   nsyn[other].avel = (signed char)packet_buffer[j++];
                if (k&8)   nsyn[other].bits = ((nsyn[other].bits&0xffffff00)|((long)packet_buffer[j++]));
                if (k&16)  nsyn[other].bits = ((nsyn[other].bits&0xffff00ff)|((long)packet_buffer[j++])<<8);
                if (k&32)  nsyn[other].bits = ((nsyn[other].bits&0xff00ffff)|((long)packet_buffer[j++])<<16);
                if (k&64)  nsyn[other].bits = ((nsyn[other].bits&0x00ffffff)|((long)packet_buffer[j++])<<24);
                if (k&128) nsyn[other].horz = (signed char)packet_buffer[j++];
                move_fifo_end[other]++;

                for(i=1;i<moves_per_packet;i++)
                {
                    copy_bytes(&nsyn[other],&input_fifo[move_fifo_end[other]&(256-1)][other],sizeof(struct input));
                    move_fifo_end[other]++;
                }

                if (j > packet_length) {debug_line((unsigned)source_name,0x243);printf(packet_length_warning,j-packet_length);}

                while (j != packet_length)
                {
                    sync_values[other][sync_head[other]&(256-1)] = packet_buffer[j++];
                    sync_head[other]++;
                }

                break;
            case 127:
                break;

            case 250:
                player_ready[other]++;
                break;
            case 255:
                game_exit(quit_message);
                break;
        }
    }
}


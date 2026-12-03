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
extern const char searching_text[];
extern char my_name[],packet_buf[];
extern short numplayers,myconnectindex,connecthead,connectpoint2[16];
extern char user_name[16][32];
extern int weapon_choice[16][17];
struct player { char gap0[0x55a];char aim_mode;char gap55b[0x12];char *palette;char tail[0xb2]; };
extern struct player players[16];
int puts(const char *);
#pragma aux puts modify exact [eax]
int to_upper(int);
#pragma aux to_upper modify exact [eax]
void wait_for_everybody(void);
#pragma aux wait_for_everybody modify exact [eax]
void send_packet(int,char *,int);
#pragma aux send_packet modify exact [eax ebx edx]
void get_packets(void);
#pragma aux get_packets modify exact [eax]
void get_names(void) {
 short i,l;
 for(l=0;my_name[l];l++) {
  user_name[myconnectindex][l]=to_upper(my_name[l]);packet_buf[l+2]=to_upper(my_name[l]);
 }
 if(numplayers>1) {
  packet_buf[0]=6;packet_buf[1]=108;packet_buf[l+2]=0;l+=3;
  puts(searching_text);wait_for_everybody();
  for(i=connecthead;i>=0;i=connectpoint2[i]) if(i!=myconnectindex) send_packet(i,packet_buf,l);
  get_packets();l=1;packet_buf[0]=9;
  for(i=0;i<10;i++) {
   weapon_choice[myconnectindex][i]=weapon_choice[0][i];packet_buf[l]=(char)weapon_choice[0][i];l++;
  }
  for(i=connecthead;i>=0;i=connectpoint2[i]) if(i!=myconnectindex) send_packet(i,packet_buf,l);
  get_packets();packet_buf[0]=10;packet_buf[1]=players[0].aim_mode;
  players[myconnectindex].aim_mode=players[0].aim_mode;
  for(i=connecthead;i>=0;i=connectpoint2[i]) if(i!=myconnectindex) send_packet(i,packet_buf,2);
  get_packets();
 }
}

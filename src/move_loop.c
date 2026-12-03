/*
 * Adapted from NBlood/Redneck-Rampage-RE game8.c, playback and prediction.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game8.c
 */
extern short numplayers,myconnectindex,connecthead,connectpoint2[16];
extern int fake_move_fifo_plc,move_fifo_plc,move_fifo_end[16],buffer_jitter;
void predict_movement(void);
#pragma aux predict_movement modify exact [eax]
void get_packets(void);
#pragma aux get_packets modify exact [eax]
char do_move_things(void);
#pragma aux do_move_things modify exact [eax]
char move_loop(void) {
 int i;
 if(numplayers>1) while(fake_move_fifo_plc<move_fifo_end[myconnectindex]) predict_movement();
 get_packets();if(numplayers<2) buffer_jitter=0;
 while(move_fifo_end[myconnectindex]-move_fifo_plc>buffer_jitter) {
  for(i=connecthead;i>=0;i=connectpoint2[i]) if(move_fifo_plc==move_fifo_end[i]) break;
  if(i>=0) break;if(do_move_things()) return 1;
 }
 return 0;
}

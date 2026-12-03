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
struct player {
 char gap0[0x214];int posx,posy,posz,horiz,ohoriz,ohorizoff;char gap22c[12];
 int oposx,oposy,oposz;char gap244[8];int posxv,posyv,poszv;char gap258[0x3c];
 short ang,oang,angvel,cursectnum;char gap29c[0x32];short horizoff;
 char gap2d0[12];short jumping_counter;char gap2de[0x18];short on_crane,i;
 char gap2fa[0x242];char gm,on_warping_sector;char gap53e[2];
 char jumping_toggle,rapid_fire_hold,on_ground;char gap543[0x17];char aim_mode;
 char gap55b[0x12];char *palette;char gap571[4];char hard_landing;char gap576[9];
 char return_to_center;char tail[0xa3];
};
extern struct player players[16];
extern short numplayers,myconnectindex;
extern int fake_move_fifo_plc,move_fifo_plc,move_fifo_end[16];
extern int myx,omyx,myxvel,myy,omyy,myyvel,myz,omyz,myzvel;
extern short myang,omyang,mycursectnum,myhoriz,omyhoriz,myhorizoff,omyhorizoff,myjumpingcounter;
extern char myjumpingtoggle,myonground,myhardlanding,myreturntocenter;
extern int myxbak[256],myybak[256],myzbak[256],myhorizbak[256];
extern short myangbak[256];
void predict_movement(void);
#pragma aux predict_movement modify exact [eax]
void correct_predicted_movement(void) {
 int i;struct player *p;
 if(numplayers<2) return;
 i=(move_fifo_plc-1)&255;p=&players[myconnectindex];
 if(p->posx==myxbak[i] && p->posy==myybak[i] && p->posz==myzbak[i] && p->horiz==myhorizbak[i] && p->ang==myangbak[i]) return;
 myx=p->posx;omyx=p->oposx;myxvel=p->posxv;
 myy=p->posy;omyy=p->oposy;myyvel=p->posyv;
 myz=p->posz;omyz=p->oposz;myzvel=p->poszv;
 myang=p->ang;omyang=p->oang;mycursectnum=p->cursectnum;
 myhoriz=p->horiz;omyhoriz=p->ohoriz;myhorizoff=p->horizoff;omyhorizoff=p->ohorizoff;
 myjumpingcounter=p->jumping_counter;myjumpingtoggle=p->jumping_toggle;myonground=p->on_ground;
 myhardlanding=p->hard_landing;myreturntocenter=p->return_to_center;
 fake_move_fifo_plc=move_fifo_plc;
 while(fake_move_fifo_plc<move_fifo_end[myconnectindex]) predict_movement();
}

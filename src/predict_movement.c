/*
 * Adapted from NBlood/Redneck-Rampage-RE game8.c, movement prediction.
 * Copyright (C) 1996, 2003 - 3D Realms Entertainment
 * Copyright (C) 2017-2019 Nuke.YKT
 * Original source: 1996 - Todd Replogle, Ken Silverman.
 * Prepared for public release: 03/21/2003 - Charlie Wiederhold, 3D Realms.
 *
 * This file is free software under the GNU General Public License,
 * version 2 or (at your option) any later version.
 * Distributed without any warranty, including MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See GPL-2.0.TXT for the license.
 *
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game8.c
 * Helpers: upstream DUKE3D.H and PRAGMAS.H; see also BUILDLIC.TXT.
 */
struct player {
 char gap_0[712];
 short curr_weapon;
 char gap_2ca[22];
 short knee_incs;
 short access_incs;
 char gap_2e4[8];
 short kickback_pic;
 char gap_2ee[8];
 short on_crane;
 short i;
 char gap_2fa[6];
 short fist_incs;
 short one_eighty_count;
 char gap_304[542];
 short steroids_amount;
 char gap_524[12];
 short transporter_hold;
 char gap_532[11];
 char on_warping_sector;
 char gap_53e[20];
 char jetpack_on;
 char spritebridge;
 char gap_554[6];
 char aim_mode;
 char gap_55b[82];
 int OnMotorcycle;
 char gap_5b1[32];
 int OnBoat;
 char tail[78];
};
struct sprite {
    int x,y,z;short cstat,picnum;signed char shade;unsigned char pal,clipdist,filler;
    unsigned char xrepeat,yrepeat;signed char xoffset,yoffset;
    short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra;
};
struct sector {
 short wallptr,wallnum;int ceilingz,floorz;short ceilingstat,floorstat;
 short ceilingpicnum,ceilingheinum;signed char ceilingshade;unsigned char ceilingpal,ceilingxpanning,ceilingypanning;
 short floorpicnum,floorheinum;signed char floorshade;unsigned char floorpal,floorxpanning,floorypanning;
 char visibility,filler;short lotag,hitag,extra;
};
struct input { signed char avel,horz;short fvel,svel;unsigned bits; };
extern struct player players[16];
extern struct sprite sprites[4096];
extern struct sector sectors[1024];
extern struct input input_fifo[256][16];
extern short myconnectindex,sintable[2048];
extern int fake_move_fifo_plc;
extern int myx,omyx,myxvel,myy,omyy,myyvel,myz,omyz,myzvel;
extern short myang,omyang,mycursectnum,myhoriz,omyhoriz,myhorizoff,omyhorizoff,myjumpingcounter;
extern char myjumpingtoggle,myonground,myhardlanding,myreturntocenter,clipping;
extern int myxbak[256],myybak[256],myzbak[256],myhorizbak[256];
extern short myangbak[256];
extern int gravity,rdnk_friction;
void get_z_range(int,int,int,int,int *,int *,int *,int *,int,int);
#pragma aux get_z_range modify exact [eax ebx ecx edx]
int get_floor_z(int,int,int);
#pragma aux get_floor_z modify exact [eax ebx edx]
int get_ceiling_z(int,int,int);
#pragma aux get_ceiling_z modify exact [eax ebx edx]
void update_sector(int,int,short *);
#pragma aux update_sector modify exact [eax ebx edx]
short badguy(struct sprite *);
#pragma aux badguy modify exact [eax]
short get_angle(int,int);
#pragma aux get_angle modify exact [eax edx]
int clip_move(int *,int *,int *,short *,int,int,int,int,int,int);
#pragma aux clip_move modify exact [eax ebx ecx edx]
int push_move(int *,int *,int *,short *,int,int,int,int);
#pragma aux push_move modify exact [eax ebx ecx edx]
int floor_space(short);
#pragma aux floor_space modify exact [eax]
int ceiling_space(short);
#pragma aux ceiling_space modify exact [eax]
int mulscale16(int,int);
#pragma aux mulscale16 = "imul edx" "shrd eax,edx,16" parm nomemory [eax] [edx] value [eax] modify exact [eax edx];
int prediction_abs(int);
#pragma aux prediction_abs = "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [eax] value [eax];
int abs(int);
#pragma intrinsic(abs)
int sign(int);
#pragma aux sign = "add ebx,ebx" "sbb eax,eax" "cmp eax,ebx" "adc eax,0" parm [ebx];
#define ON_FOOT (!(p->OnMotorcycle || p->OnBoat))
/* Build angles are 0..2047 and the engine supplies the full EAX value.
 * Keep that value without an unnecessary AX sign extension. */
int angle_value(short);
#pragma aux angle_value = parm nomemory [ax] value [eax] modify exact [];
/* The verifier guards six entry register choices and eleven stack offsets. */
void predict_movement(void)
{
 struct input *syn;struct player *p;
 short psect,psectlotag,tempsect,backcstat;
 int i,j,k,doubvel,fz,cz,hz,lz,x,y;unsigned sb_snum;char shrunk,spritebridge;
 syn=&input_fifo[fake_move_fifo_plc&255][myconnectindex];p=&players[myconnectindex];
 backcstat=sprites[p->i].cstat;sprites[p->i].cstat&=~257;sb_snum=syn->bits;
 psect=mycursectnum;psectlotag=sectors[psect].lotag;spritebridge=0;
 shrunk=sprites[p->i].yrepeat<8;
 if(clipping==0 && (sectors[psect].floorpicnum==1089 || psect<0 || psect>=1024)) {myx=omyx;myy=omyy;}
 else {omyx=myx;omyy=myy;}
 omyhoriz=myhoriz;omyhorizoff=myhorizoff;omyz=myz;omyang=myang;
 get_z_range(myx,myy,myz,psect,&cz,&hz,&fz,&lz,163,0x10001);
 j=get_floor_z(psect,myx,myy);
 if((lz&49152)==16384 && psectlotag==1 && prediction_abs(myz-j)>14336) psectlotag=0;
 if(p->aim_mode==0 && myonground && psectlotag!=2 && (sectors[psect].floorstat&2)) {
  x=myx+(sintable[(myang+512)&2047]>>5);y=myy+(sintable[myang&2047]>>5);
  tempsect=psect;update_sector(x,y,&tempsect);
  if(tempsect>=0) {
   k=get_floor_z(psect,x,y);
   if(psect==tempsect) myhorizoff+=mulscale16(j-k,160);
   else if(prediction_abs(get_floor_z(tempsect,x,y)-k)<=1024) myhorizoff+=mulscale16(j-k,160);
  }
 }
 if(myhorizoff>0) myhorizoff-=((myhorizoff>>3)+1);
 else if(myhorizoff<0) myhorizoff+=(((-myhorizoff)>>3)+1);
 if(hz>=0 && (hz&49152)==49152) {
  hz&=4095;if(sprites[hz].statnum==1 && sprites[hz].extra>=0) {hz=0;cz=get_ceiling_z(psect,myx,myy);}
 }
 if(lz>=0 && (lz&49152)==49152) {
  j=lz&4095;
  if((sprites[j].cstat&33)==33) {psectlotag=0;spritebridge=1;}
  if(badguy(&sprites[j]) && sprites[j].xrepeat>24 && prediction_abs(sprites[p->i].z-sprites[j].z)<21504) {
   j=angle_value(get_angle(sprites[j].x-myx,sprites[j].y-myy));
   myxvel-=sintable[(j+512)&2047]<<4;myyvel-=sintable[j&2047]<<4;
  }
 }
 if(sprites[p->i].extra<=0) {
  if(psectlotag==2) {
   if(p->on_warping_sector==0) if(prediction_abs(myz-fz)>5120) myz+=348;
   clip_move(&myx,&myy,&myz,&mycursectnum,0,0,164,1024,1024,0x10001);
  }
  update_sector(myx,myy,&mycursectnum);push_move(&myx,&myy,&myz,&mycursectnum,128,1024,5120,0x10001);
  myhoriz=100;myhorizoff=0;goto end_input;
 }
 doubvel=4;if(p->on_crane>=0) goto horiz_only;
 if(p->one_eighty_count<0) myang+=128;i=40;
 if(psectlotag==2) {
  myjumpingcounter=0;
  if((sb_snum&1) && ON_FOOT) {if(myzvel>0) myzvel=0;myzvel-=348;if(myzvel<-1536) myzvel=-1536;}
  else if((sb_snum&2) && ON_FOOT) {if(myzvel<0) myzvel=0;myzvel+=348;if(myzvel>1536) myzvel=1536;}
  else {
   if(myzvel<0) {myzvel+=256;if(myzvel>0) myzvel=0;}
   if(myzvel>0) {myzvel-=256;if(myzvel<0) myzvel=0;}
  }
  if(myzvel>2048) myzvel>>=1;myz+=myzvel;
  if(myz>fz-3840) myz+=((fz-3840)-myz)>>1;
  if(myz<cz+1024) {myz=cz+1024;myzvel=0;}
 } else if(p->jetpack_on) {
  myonground=0;myjumpingcounter=0;myhardlanding=0;
  if(p->jetpack_on<11) myz-=p->jetpack_on<<7;
  if(shrunk) j=512;else j=2048;
  if((sb_snum&1) && ON_FOOT) myz-=j;if((sb_snum&2) && ON_FOOT) myz+=j;
  if(shrunk==0 && (psectlotag==0 || psectlotag==2)) k=32;else k=16;
  if(myz>fz-(k<<8)) myz+=((fz-(k<<8))-myz)>>1;
  if(myz<cz+4608) myz=cz+4608;
 } else if(psectlotag!=2) {
  if(psectlotag==1 && p->spritebridge==0) {if(shrunk==0) i=34;else i=12;}
  if(myz<fz-(i<<8) && (floor_space(psect)|ceiling_space(psect))==0) {
   if((sb_snum&3)==0 && ON_FOOT && myonground && (sectors[psect].floorstat&2) && myz>=fz-(i<<8)-4096) myz=fz-(i<<8);
   else {myonground=0;myzvel+=gravity+80;if(myzvel>=6144) myzvel=6144;}
  } else {
   if(psectlotag!=1 && psectlotag!=2 && myonground==0 && myzvel>3072) myhardlanding=myzvel>>10;
   myonground=1;
   if(i==40) {k=((fz-(i<<8))-myz)>>1;if(prediction_abs(k)<256) k=0;myz+=k;myzvel-=768;if(myzvel<0) myzvel=0;}
   else if(myjumpingcounter==0) {
    myz+=((fz-(i<<7))-myz)>>1;
    if(p->on_warping_sector==0 && myz>fz-4096) {myz=fz-4096;myzvel>>=1;}
   }
   if((sb_snum&2) && ON_FOOT) myz+=2816;
   if((sb_snum&1)==0 && ON_FOOT && myjumpingtoggle==1) myjumpingtoggle=0;
   else if((sb_snum&1) && ON_FOOT && myjumpingtoggle==0) {
    if(myjumpingcounter==0) if(fz-cz>14336) {myjumpingcounter=1;myjumpingtoggle=1;}
   }
  }
  if(myjumpingcounter) {
   if((sb_snum&1)==0 && ON_FOOT && myjumpingtoggle==1) myjumpingtoggle=0;
   if(myjumpingcounter<1280) {
    if(psectlotag==1 && myjumpingcounter>768) {myjumpingcounter=0;myzvel=-512;}
    else {myzvel-=sintable[(1920+myjumpingcounter)&2047]/12;myjumpingcounter+=180;myonground=0;}
   } else {myjumpingcounter=0;myzvel=0;}
  }
  myz+=myzvel;
  if(myz<cz+1024) {myjumpingcounter=0;if(myzvel<0) myxvel=myyvel=0;myzvel=128;myz=cz+1024;}
 }
 if(p->fist_incs || p->transporter_hold>2 || myhardlanding || p->access_incs>0 || p->knee_incs>0 || (p->curr_weapon==8 && p->kickback_pic>1 && p->kickback_pic<4)) {doubvel=0;myxvel=0;myyvel=0;}
 else if(syn->avel) {
  int tempang;tempang=syn->avel<<1;
  if(psectlotag==2) myang+=(tempang-(tempang>>3))*sign(doubvel);else myang+=tempang*sign(doubvel);
  myang&=2047;
 }
 if(myxvel || myyvel || syn->fvel || syn->svel) {
  if(p->steroids_amount>0 && p->steroids_amount<400) doubvel<<=1;
  myxvel+=(syn->fvel*doubvel)<<6;myyvel+=(syn->svel*doubvel)<<6;
  if((p->curr_weapon==0 && p->kickback_pic>10 && myonground) || (myonground && (sb_snum&2) && ON_FOOT)) {
   myxvel=mulscale16(myxvel,rdnk_friction-8192);myyvel=mulscale16(myyvel,rdnk_friction-8192);
  } else {
   if(psectlotag==2) {myxvel=mulscale16(myxvel,rdnk_friction-5120);myyvel=mulscale16(myyvel,rdnk_friction-5120);}
   else {myxvel=mulscale16(myxvel,rdnk_friction);myyvel=mulscale16(myyvel,rdnk_friction);}
  }
  if(abs(myxvel)<2048 && abs(myyvel)<2048) myxvel=myyvel=0;
  if(shrunk) {
   myxvel=mulscale16(myxvel,rdnk_friction-(rdnk_friction>>1)+(rdnk_friction>>2));
   myyvel=mulscale16(myyvel,rdnk_friction-(rdnk_friction>>1)+(rdnk_friction>>2));
  }
 }
horiz_only:
 if(psectlotag==1 || spritebridge==1) i=1024;else i=5120;
 clip_move(&myx,&myy,&myz,&mycursectnum,myxvel,myyvel,164,1024,i,0x10001);
 push_move(&myx,&myy,&myz,&mycursectnum,164,1024,1024,0x10001);
 if(p->jetpack_on==0 && psectlotag!=1 && psectlotag!=2 && shrunk) myz+=7680;
 if((sb_snum&(1<<18)) || myhardlanding) myreturntocenter=9;
 if(sb_snum&(1<<13)) {myreturntocenter=9;if(sb_snum&32) myhoriz+=6;myhoriz+=6;}
 else if(sb_snum&(1<<14)) {myreturntocenter=9;if(sb_snum&32) myhoriz-=6;myhoriz-=6;}
 else if((sb_snum&8) && ON_FOOT) {if(sb_snum&32) myhoriz+=6;myhoriz+=6;}
 else if((sb_snum&16) && ON_FOOT) {if(sb_snum&32) myhoriz-=6;myhoriz-=6;}
 if(myreturntocenter>0) if(!(sb_snum&(1<<13)) && !(sb_snum&(1<<14))) {myreturntocenter--;myhoriz+=33-myhoriz/3;}
 if(p->aim_mode) myhoriz+=syn->horz>>1;
 else {if(myhoriz>95 && myhoriz<105) myhoriz=100;if(myhorizoff>-5 && myhorizoff<5) myhorizoff=0;}
 if(myhardlanding>0) {myhardlanding--;myhoriz-=myhardlanding<<4;}
 if(myhoriz>299) myhoriz=299;else if(myhoriz<-99) myhoriz=-99;
 if(p->knee_incs>0) {myhoriz-=48;myreturntocenter=9;}
end_input:
 myxbak[fake_move_fifo_plc&255]=myx;myybak[fake_move_fifo_plc&255]=myy;myzbak[fake_move_fifo_plc&255]=myz;
 myangbak[fake_move_fifo_plc&255]=myang;myhorizbak[fake_move_fifo_plc&255]=myhoriz;fake_move_fifo_plc++;
 sprites[p->i].cstat=backcstat;
}

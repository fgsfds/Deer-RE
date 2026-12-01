/*
 * Adapted from NBlood/Redneck-Rampage-RE menus3.c and PRAGMAS.H, overhead map drawing.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/menus3.c
 * Fixed-point helpers: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/PRAGMAS.H
 */

#define MAXSECTORS 1024
#define MAXWALLS 8192
#define MAXSPRITES 4096
#define MAXTILES 9216
#define MAXSTATUS 1024
#define MAXPLAYERS 16
#define CLIPMASK0 (((1L)<<16)+1L)
#define MAXSLEEPDIST  16384
#define SLEEPTIME 24*64
#define FOURSLEIGHT (1<<8)
#define NUM_SOUNDS 500
#define    PHEIGHT (40<<8)
#define MODE_MENU       1
#define MODE_RESTART    32
#define random_angle 8
#define TRAND krand()
#define MAX_WEAPONS  17
#define KNEE_WEAPON    0
#define rnd(X) ((TRAND>>8)>=(255-(X)))
#define ACTIVATOR 2
#define DESTRUCTO 36
#define RRTILE63 63
#define NAKED1 1115
#define STATUE 1168
#define BLOODPOOL 1303
#define JIBS6 1515
#define SCRAP1 1605
#define SHOTSPARK1 1764
#define APLAYER 3845
#define DRONE 4916
#define FEM10 5581
#define ATOMICHEALTH 5595
#define EMPTYBOAT 7233
#define RRTILE7768 7768
#define RRTILE7820 7820
#define TORNADO 1930
#define DOGRUN 4260
#define HEN 4861
#define MINION 5120
#define COW 5317
#define COOT 5376
#define BIKER 5995
#define MINIONBOAT 7192
#define HULKBOAT 7199
#define RABBIT 7280
#define ROCK 8035
#define ROCK2 8036
#define SQUISHED                        69
#define DUKE_GOTHEALTHATLOW            229
typedef struct
{
	short wallptr, wallnum;
	long ceilingz, floorz;
	short ceilingstat, floorstat;
	short ceilingpicnum, ceilingheinum;
	signed char ceilingshade;
	char ceilingpal, ceilingxpanning, ceilingypanning;
	short floorpicnum, floorheinum;
	signed char floorshade;
	char floorpal, floorxpanning, floorypanning;
	char visibility, filler;
	short lotag, hitag, extra;
} sectortype;
typedef struct
{
	long x, y;
	short point2, nextwall, nextsector, cstat;
	short picnum, overpicnum;
	signed char shade;
	char pal, xrepeat, yrepeat, xpanning, ypanning;
	short lotag, hitag, extra;
} walltype;
typedef struct
{
	long x, y, z;
	short cstat, picnum;
	signed char shade;
	char pal, clipdist, filler;
	unsigned char xrepeat, yrepeat;
	signed char xoffset, yoffset;
	short sectnum, statnum;
	short ang, owner, xvel, yvel, zvel;
	short lotag, hitag, extra;
} spritetype;
typedef struct player_struct
{
    long zoom,exitx,exity,loogiex[64],loogiey[64],numloogs,loogcnt;
    long posx, posy, posz, horiz, ohoriz, ohorizoff, invdisptime;
    long bobposx,bobposy,oposx,oposy,oposz,pyoff,opyoff;
    long posxv,posyv,poszv,last_pissed_time,truefz,truecz;
    long player_par,visibility;
    long bobcounter,weapon_sway;
    long pals_time,randomflamex,crack_time;
    long at280; // stairs
    short fogtype; // unused
    long at286, at28a; // noisepos
    short at28e; // donoise
    long at290; // noiseradius

    short ang,oang,angvel,cursectnum,look_ang,last_extra;
    short ammo_amount[MAX_WEAPONS],wackedbyactor,frag,fraggedself;

    short curr_weapon, last_weapon, tipincs, horizoff, wantweaponfire;
    short holoduke_amount,newowner,hurt_delay,hurt_delay2,hbomb_hold_delay;
    short jumping_counter,airleft,knee_incs,access_incs;
    short fta,ftq,access_wallnum,access_spritenum;
    short kickback_pic,got_access,weapon_ang,firstaid_amount;
    short somethingonplayer,on_crane,i,one_parallax_sectnum;
    short over_shoulder_on,random_club_frame,fist_incs;
    short one_eighty_count,cheat_phase;
    short dummyplayersprite,extra_extra8,quick_kick;
    short heat_amount,actorsqu,timebeforeexit,customexitsound;

    short weaprecs[256],weapreccnt,interface_toggle_flag;

    short rotscrnang,dead_flag,show_empty_weapon;
    short scuba_amount,jetpack_amount,steroids_amount,shield_amount;
    short holoduke_on,pycount,weapon_pos,frag_ps,subweapon;
    short transporter_hold,last_full_weapon,footprintshade,boot_amount;

    int scream_voice;

    char gm,on_warping_sector,footprintcount;
    char hbomb_on,jumping_toggle,rapid_fire_hold,on_ground;
    char name[13],inven_icon,buttonpalette;

    char jetpack_on,spritebridge,lastrandomspot;
    char scuba_on,footprintpal,heat_on;

    char  holster_weapon,falling_counter,aim_mode;
    char  gotweapon[MAX_WEAPONS],refresh_inventory,*palette;

    char toggle_key_flag,knuckle_incs; // ,select_dir;
    char walking_snd_toggle, palookup, hard_landing;
    char max_secret_rooms,secret_rooms,/*fire_flag,*/pals[3];
    short max_actors_killed,actors_killed;
    char return_to_center;
    short keys[5];
    short at57c; // hbomb_time
    long at57e; // hbomb_offset
    long at582; // unused ?
    short drunkang, eatang, drink_amt, eat;
    long at58e, at592; // drunk, eat timer
    char at596, at597, at598, at599, at59a; // justdrunk, justeat, unused, shotstate[2]
    short at59b, at59d; // recoil, yehaa
    long OnMotorcycle;
    long MotoOnGround;
    long raat5b5;
    long raat5b9;
    short MotoSpeed;
    short TiltStatus;
    short raat5c1;
    short VBumpTarget;
    short VBumpNow;
    long raat5c7;
    short TurbCount;
    short raat5cd;
    short raat5cf;
    long OnBoat, NotOnWater, raat5d9, raat5dd, raat5e1, SeaSick, nocheat, DrugMode;
    short raat5f1, raat5f3, raat5f5;
    long raat5f7;
    short SlotWin;
    long raat5fd, raat601;
    short raat605, raat607, raat609;
    long raat60b;
    long deer_at60f;char deer_tail[16];
};

typedef struct weaponhit
{
    char cgg;
    short picnum,ang,extra,owner,movflag;
    short tempang,actorstayput,dispicnum;
    short timetosleep;
    long floorz,ceilingz,lastvx,lastvy,bposx,bposy,bposz;
    long temp_data[6];
};


typedef struct
{
    char *ptr;
    volatile char lock;
    int  length, num;
} SAMPLE;
typedef struct
{
    short i;
    int voice;
} SOUNDOWNER;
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

extern spritetype sprite[MAXSPRITES],*g_sp;
extern sectortype sector[MAXSECTORS];
extern walltype wall[MAXWALLS];
extern struct player_struct ps[MAXPLAYERS];
extern struct weaponhit hittype[MAXSPRITES];
extern short g_i,g_p,otherp,WindTime,WindDir,word_119BD8,word_119BDA,word_119BDC;
extern long g_x,*g_t,*insptr,*actorscrptr[MAXTILES];
extern char killit_flag;
extern SAMPLE Sound[NUM_SOUNDS];
extern SOUNDOWNER SoundOwner[NUM_SOUNDS][4];
extern short headspritesect[MAXSECTORS+1],nextspritesect[MAXSPRITES];
extern short headspritestat[MAXSTATUS+1],nextspritestat[MAXSPRITES];

#define TICSPERFRAME 4
#define MOVEFIFOSIZ 256
#define MAXANIMATES 64
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define T1 hittype[i].temp_data[0]
#define OW sprite[i].owner
#define PN sprite[i].picnum
#define SLT sprite[i].lotag
#define SHT sprite[i].hitag
#define SX sprite[i].x
#define SY sprite[i].y
#define SZ sprite[i].z
#define SECT sprite[i].sectnum
#define SA sprite[i].ang
#define CLIPMASK1 0x1000040L
#define RESPAWN 9
#define TRANSPORTERSTAR 1398
#define APLAYERTOP 3840
#define RRTILE7169 7169
#define RRTILE7191 7191
#define RRTILE7424 7424
extern short connecthead,connectpoint2[16],myconnectindex,screenpeek,camsprite;
extern long animatecnt,*animateptr[64],animategoal[64],animatevel[64];
extern short animatesect[64];
extern long myz,myzvel,myzbak[MOVEFIFOSIZ],movefifoplc;
extern short sintable[2048];
long FindDistance2D(long,long);
#pragma aux FindDistance2D modify exact [eax edx]
long FindDistance3D(long,long,long);
#pragma aux FindDistance3D modify exact [eax ebx edx]
void stopinterpolation(long *);
#pragma aux stopinterpolation modify exact [eax]
void setinterpolation(long *);
#pragma aux setinterpolation modify exact [eax]
short callsound(short,short);
#pragma aux callsound modify exact [eax]
long dist(spritetype *,spritetype *);
#pragma aux dist modify exact [eax edx]
void xyzmirror(short,short);
#pragma aux xyzmirror modify exact [eax]
short badguypic(short);
#pragma aux badguypic modify exact [eax]
short badguy(spritetype *);
#pragma aux badguy modify exact [eax]
short spawn(short,short);
#pragma aux spawn modify exact [eax edx]
int changespritestat(short,short);
#pragma aux changespritestat modify exact [eax edx]
void hitscan(long,long,long,short,long,long,long,short *,short *,short *,long *,long *,long *,unsigned long);
#pragma aux hitscan modify exact [eax ebx ecx edx]
int krand(void);
#pragma aux krand modify exact [eax]
extern char vidoption,vgacompatible;
extern long yxaspect,xdim,ydim,totalclock,windowx1,windowy1,windowx2,windowy2,picanm[9216];
extern short numsectors,tilesizx[9216],tilesizy[9216];
extern char show2dsector[128];
void setbrightness(long,char *);
#pragma aux setbrightness modify exact [eax ebx ecx edx]
void drawline256(long,long,long,long,unsigned char);
#pragma aux drawline256 modify exact [eax ebx ecx edx]
/* The original calls promote all arguments to full 32-bit values. */
void rotatesprite(long,long,long,long,long,long,long,long,long,long,long,long);
#pragma aux rotatesprite modify exact [eax ebx ecx edx]
long mulscale(long,long,long);
#pragma aux mulscale = "imul edx" "shrd eax,edx,cl" parm nomemory [eax][edx][ecx] value [eax] modify exact [eax edx];
long mulscale16(long,long);
#pragma aux mulscale16 = "imul edx" "shrd eax,edx,16" parm nomemory [eax][edx] value [eax] modify exact [eax edx];
long dmulscale16(long,long,long,long);
#pragma aux dmulscale16 = "imul edx" "mov ebx,eax" "mov eax,esi" "mov esi,edx" "imul edi" "add eax,ebx" "adc edx,esi" "shrd eax,edx,16" parm nomemory [eax][edx][esi][edi] value [eax] modify exact [eax ebx edx esi];
long klabs(long);
#pragma aux klabs = "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [eax] value [eax] modify exact [eax];

/* Guarded replacements preserve original stack slots and register scheduling. */
void draw_overhead_map(long cposx, long cposy, long czoom, short cang)
{
        long i, j, k, l, x1, y1, x2, y2, x3, y3, x4, y4, ox, oy, xoff, yoff;
        long dax, day, cosang, sinang, xspan, yspan, sprx, spry;
        long xrepeat, yrepeat, z1, z2, startwall, endwall, tilenum, daang;
        long xvect, yvect, xvect2, yvect2;
        short p, nextp;
        char col;
        walltype *wal, *wal2;
        spritetype *spr;
struct {long x,y,zoom;} coords;
coords.x=cposx;coords.y=cposy;coords.zoom=czoom;


        xvect = sintable[(-cang)&2047] * coords.zoom;
        yvect = sintable[(1536-cang)&2047] * coords.zoom;
        xvect2 = mulscale16(xvect,yxaspect);
        yvect2 = mulscale16(yvect,yxaspect);

                //Draw red lines
        for(i=0;i<numsectors;i++)
        {
                if (!(show2dsector[i>>3]&(1<<(i&7)))) continue;

                startwall = sector[i].wallptr;
                endwall = sector[i].wallptr + sector[i].wallnum;

                z1 = sector[i].ceilingz; z2 = sector[i].floorz;

                for(j=startwall,wal=&wall[startwall];j<endwall;j++,wal++)
                {
                        k = wal->nextwall; if (k < 0) continue;

                        //if ((show2dwall[j>>3]&(1<<(j&7))) == 0) continue;
                        //if ((k > j) && ((show2dwall[k>>3]&(1<<(k&7))) > 0)) continue;

                        if (sector[wal->nextsector].ceilingz == z1)
                                if (sector[wal->nextsector].floorz == z2)
                                        if (((wal->cstat|wall[wal->nextwall].cstat)&(16+32)) == 0) continue;

                        col = 139; //red
                        if ((wal->cstat|wall[wal->nextwall].cstat)&1) col = 234; //magenta

                        if (!(show2dsector[wal->nextsector>>3]&(1<<(wal->nextsector&7))))
                                col = 24;
            else continue;

                        ox = wal->x-coords.x; oy = wal->y-coords.y;
                        x1 = dmulscale16(ox,xvect,-oy,yvect)+(xdim<<11);
                        y1 = dmulscale16(oy,xvect2,ox,yvect2)+(ydim<<11);

                        wal2 = &wall[wal->point2];
                        ox = wal2->x-coords.x; oy = wal2->y-coords.y;
                        x2 = dmulscale16(ox,xvect,-oy,yvect)+(xdim<<11);
                        y2 = dmulscale16(oy,xvect2,ox,yvect2)+(ydim<<11);

                        drawline256(x1,y1,x2,y2,col);
                }
        }

                //Draw sprites
        k = ps[screenpeek].i;
        for(i=0;i<numsectors;i++)
        {
                if (!(show2dsector[i>>3]&(1<<(i&7)))) continue;
                for(j=headspritesect[i];j>=0;j=nextspritesect[j])
                        //if ((show2dsprite[j>>3]&(1<<(j&7))) > 0)
                        {
                spr = &sprite[j];

                if (j == k || (spr->cstat&0x8000) || spr->cstat == 257 || spr->xrepeat == 0) continue;

                                col = 71; //cyan
                                if (spr->cstat&1) col = 234; //magenta

                                sprx = spr->x;
                                spry = spr->y;

                if( (spr->cstat&257) != 0) switch (spr->cstat&48)
                                {
                    case 0: break;
                    case 16: break;
                    case 32:

                                                tilenum = spr->picnum;
                                                xoff = (long)((signed char)((picanm[tilenum]>>8)&255))+((long)spr->xoffset);
                                                yoff = (long)((signed char)((picanm[tilenum]>>16)&255))+((long)spr->yoffset);
                                                if ((spr->cstat&4) > 0) xoff = -xoff;
                                                if ((spr->cstat&8) > 0) yoff = -yoff;

                                                k = spr->ang;
                                                cosang = sintable[(k+512)&2047]; sinang = sintable[k];
                                                xspan = tilesizx[tilenum]; xrepeat = spr->xrepeat;
                                                yspan = tilesizy[tilenum]; yrepeat = spr->yrepeat;

                                                dax = ((xspan>>1)+xoff)*xrepeat; day = ((yspan>>1)+yoff)*yrepeat;
                                                x1 = sprx + dmulscale16(sinang,dax,cosang,day);
                                                y1 = spry + dmulscale16(sinang,day,-cosang,dax);
                                                l = xspan*xrepeat;
                                                x2 = x1 - mulscale16(sinang,l);
                                                y2 = y1 + mulscale16(cosang,l);
                                                l = yspan*yrepeat;
                                                k = -mulscale16(cosang,l); x3 = x2+k; x4 = x1+k;
                                                k = -mulscale16(sinang,l); y3 = y2+k; y4 = y1+k;

                                                ox = x1-coords.x; oy = y1-coords.y;
                                                x1 = dmulscale16(ox,xvect,-oy,yvect);
                                                y1 = dmulscale16(oy,xvect2,ox,yvect2);

                                                ox = x2-coords.x; oy = y2-coords.y;
                                                x2 = dmulscale16(ox,xvect,-oy,yvect);
                                                y2 = dmulscale16(oy,xvect2,ox,yvect2);

                                                ox = x3-coords.x; oy = y3-coords.y;
                                                x3 = dmulscale16(ox,xvect,-oy,yvect);
                                                y3 = dmulscale16(oy,xvect2,ox,yvect2);

                                                ox = x4-coords.x; oy = y4-coords.y;
                                                x4 = dmulscale16(ox,xvect,-oy,yvect);
                                                y4 = dmulscale16(oy,xvect2,ox,yvect2);

                                                drawline256(x1+(xdim<<11),y1+(ydim<<11),
                                                                                x2+(xdim<<11),y2+(ydim<<11),col);

                                                drawline256(x2+(xdim<<11),y2+(ydim<<11),
                                                                                x3+(xdim<<11),y3+(ydim<<11),col);

                                                drawline256(x3+(xdim<<11),y3+(ydim<<11),
                                                                                x4+(xdim<<11),y4+(ydim<<11),col);

                                                drawline256(x4+(xdim<<11),y4+(ydim<<11),
                                                                                x1+(xdim<<11),y1+(ydim<<11),col);

                                                break;
                                }
                        }
        }

                //Draw white lines
        for(i=0;i<numsectors;i++)
        {
                if (!(show2dsector[i>>3]&(1<<(i&7)))) continue;

                startwall = sector[i].wallptr;
                endwall = sector[i].wallptr + sector[i].wallnum;

                k = -1;
                for(j=startwall,wal=&wall[startwall];j<endwall;j++,wal++)
                {
                        if (wal->nextwall >= 0) continue;

                        //if ((show2dwall[j>>3]&(1<<(j&7))) == 0) continue;

                        if (tilesizx[wal->picnum] == 0) continue;
                        if (tilesizy[wal->picnum] == 0) continue;

                        if (j == k)
                                { x1 = x2; y1 = y2; }
                        else
                        {
                                ox = wal->x-coords.x; oy = wal->y-coords.y;
                                x1 = dmulscale16(ox,xvect,-oy,yvect)+(xdim<<11);
                                y1 = dmulscale16(oy,xvect2,ox,yvect2)+(ydim<<11);
                        }

                        k = wal->point2; wal2 = &wall[k];
                        ox = wal2->x-coords.x; oy = wal2->y-coords.y;
                        x2 = dmulscale16(ox,xvect,-oy,yvect)+(xdim<<11);
                        y2 = dmulscale16(oy,xvect2,ox,yvect2)+(ydim<<11);

                        drawline256(x1,y1,x2,y2,24);
                }
        }

         /* Deer additionally draws status-1 markers before the player list.
          * After reading picnum, the original indexes sprite fields by that
          * tile value; preserve the measured behavior. */
         for(p=headspritestat[1];p>=0;p=nextp)
         {
          nextp=nextspritestat[p];
          ox=sprite[p].x-coords.x;oy=sprite[p].y-coords.y;
          daang=(sprite[p].ang-cang)&2047;
          x1=mulscale(ox,xvect,16)-mulscale(oy,yvect,16);
          y1=mulscale(oy,xvect2,16)+mulscale(ox,yvect2,16);
          p=sprite[p].picnum;
          j=mulscale(coords.zoom*(sprite[p].yrepeat+1),yxaspect,16);
          if(j<22000)j=22000;
          else if(j>(65536<<1))j=(65536<<1);
          rotatesprite((x1<<4)+(xdim<<15),(y1<<4)+(ydim<<15),j,
           daang,p,sprite[p].shade,sprite[p].pal,
           (sprite[p].cstat&2)>>1,windowx1,windowy1,windowx2,windowy2);
         }

         for(p=connecthead;p >= 0;p=connectpoint2[p])
         {
          if(ud.scrollmode && p == screenpeek) continue;

          ox = sprite[ps[p].i].x-coords.x; oy = sprite[ps[p].i].y-coords.y;
                  daang = (sprite[ps[p].i].ang-cang)&2047;
                  if (p == screenpeek) { ox = 0; oy = 0; daang = 0; }
                  x1 = mulscale(ox,xvect,16) - mulscale(oy,yvect,16);
                  y1 = mulscale(oy,xvect2,16) + mulscale(ox,yvect2,16);

          if(p == screenpeek || ud.coop == 1 )
          {
              if (ps[p].OnMotorcycle)
                  i = RRTILE7169;
              else if (ps[p].OnBoat)
                  i = RRTILE7191;
              else
                if(sprite[ps[p].i].xvel > 16 && ps[p].on_ground)
                    i = APLAYERTOP+((totalclock>>4)&3);
                else
                    i = APLAYERTOP;

                j = klabs(ps[p].truefz-ps[p].posz)>>8;
                j = mulscale(coords.zoom*(sprite[ps[p].i].yrepeat+j),yxaspect,16);

                if(j < 22000) j = 22000;
                else if(j > (65536<<1)) j = (65536<<1);

                if (ps[p].OnMotorcycle)
                    rotatesprite((x1<<4)+(xdim<<15),(y1<<4)+(ydim<<15),j>>1,
                        daang,i,sprite[ps[p].i].shade,sprite[ps[p].i].pal,
                        (sprite[ps[p].i].cstat&2)>>1,windowx1,windowy1,windowx2,windowy2);
                else if(ps[p].OnBoat)
                    rotatesprite((x1<<4)+(xdim<<15),(y1<<4)+(ydim<<15),j>>1,
                        daang,i,sprite[ps[p].i].shade,sprite[ps[p].i].pal,
                        (sprite[ps[p].i].cstat&2)>>1,windowx1,windowy1,windowx2,windowy2);
                else
                rotatesprite((x1<<4)+(xdim<<15),(y1<<4)+(ydim<<15),j,
                    daang,i,sprite[ps[p].i].shade,sprite[ps[p].i].pal,
                    (sprite[ps[p].i].cstat&2)>>1,windowx1,windowy1,windowx2,windowy2);
          }
         }
}

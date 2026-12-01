/*
 * Adapted from NBlood/Redneck-Rampage-RE game3.c and PRAGMAS.H, view helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game3.c
 * Fixed-point reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/PRAGMAS.H
 */
struct player {
    char gap_0[532];
    int posx;
    int posy;
    int posz;
    int horiz;
    int ohoriz;
    int ohorizoff;
    char gap_22c[12];
    int oposx;
    int oposy;
    int oposz;
    int pyoff;
    int opyoff;
    char gap_24c[16];
    int truefz;
    int truecz;
    char gap_264[4];
    int visibility;
    char gap_26c[24];
    short fogtype;
    char gap_286[14];
    short ang;
    short oang;
    char gap_298[2];
    short cursectnum;
    short look_ang;
    char gap_29e[48];
    short horizoff;
    char gap_2d0[4];
    short newowner;
    char gap_2d6[32];
    short on_crane;
    short i;
    char gap_2fa[2];
    short over_shoulder_on;
    char gap_2fe[597];
    char spritebridge;
    char tail[207];
};
extern struct player players[16];
struct wall { int x,y;short point2,nextwall,nextsector;char tail[18]; };
struct sector { short wallptr,wallnum;char tail[36]; };
struct sprite { int x,y,z;short cstat,picnum;signed char shade;char gap[7];short sectnum;char tail[18]; };
extern struct wall walls[8192];
extern struct sector sectors[1024];
extern struct sprite sprites[4096];
extern short numsectors,sintable[2048];
void get_zs_of_slope(int,int,int,int *,int *);
#pragma aux get_zs_of_slope modify exact [eax ebx ecx edx]
int inside(int,int,short);
#pragma aux inside modify exact [eax ebx ecx edx]
void update_sector_z(int,int,int,short *);
#pragma aux update_sector_z modify exact [eax ebx ecx edx]
int mulscale16(int,int);
#pragma aux mulscale16 = "imul edx" "shrd eax,edx,16" parm nomemory [eax] [edx] value [eax] modify exact [eax edx];
int mulscale28(int,int);
#pragma aux mulscale28 = "imul edx" "shrd eax,edx,28" parm nomemory [eax] [edx] value [eax] modify exact [eax edx];
int divscale16(int,int);
#pragma aux divscale16 = "mov edx,eax" "sar edx,16" "shl eax,16" "idiv ebx" parm nomemory [eax] [ebx] value [eax] modify exact [eax edx];
int camera_abs(int);
#pragma aux camera_abs = "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [eax] value [eax];
#define minimum(a,b) ((a)<(b)?(a):(b))
#define maximum(a,b) ((a)>(b)?(a):(b))
extern int camera_distance,camera_clock;
extern volatile int totalclock;
void hitscan(int,int,int,short,int,int,int,short *,short *,short *,int *,int *,int *,unsigned);
#pragma aux hitscan modify exact [eax ebx ecx edx]
short get_angle(int,int);
#pragma aux get_angle modify exact [eax edx]
/* The verifier retains fifteen original stack-slot operand bytes. */
void view(struct player *pp,int *vx,int *vy,int *vz,short *vsectnum,short ang,short horiz)
{
    struct sprite *sp;int i,nx,ny,nz,hx,hy,hz,hitx,hity,hitz;
    short bakcstat,hitsect,hitwall,hitsprite,daang;
    nx=sintable[(ang+1536)&2047]>>4;
    ny=sintable[(ang+1024)&2047]>>4;
    nz=(horiz-100)*128;
    sp=&sprites[pp->i];
    bakcstat=sp->cstat;sp->cstat&=(short)~0x101;
    update_sector_z(*vx,*vy,*vz,vsectnum);
    hitscan(*vx,*vy,*vz,*vsectnum,nx,ny,nz,&hitsect,&hitwall,&hitsprite,&hitx,&hity,&hitz,0x1000040);
    if(*vsectnum<0) {sp->cstat=bakcstat;return;}
    hx=hitx-*vx;hy=hity-*vy;
    if(camera_abs(nx)+camera_abs(ny)>camera_abs(hx)+camera_abs(hy)) {
        *vsectnum=hitsect;
        if(hitwall>=0) {
            daang=get_angle(walls[walls[hitwall].point2].x-walls[hitwall].x,walls[walls[hitwall].point2].y-walls[hitwall].y);
            i=nx*sintable[daang]+ny*sintable[(daang+1536)&2047];
            if(camera_abs(nx)>camera_abs(ny)) hx-=mulscale28(nx,i);
            else hy-=mulscale28(ny,i);
        } else if(hitsprite<0) {
            if(camera_abs(nx)>camera_abs(ny)) hx-=nx>>5;
            else hy-=ny>>5;
        }
        if(camera_abs(nx)>camera_abs(ny)) i=divscale16(hx,nx);
        else i=divscale16(hy,ny);
        if(i<camera_distance) camera_distance=i;
    }
    *vx=*vx+mulscale16(nx,camera_distance);
    *vy=*vy+mulscale16(ny,camera_distance);
    *vz=*vz+mulscale16(nz,camera_distance);
    camera_distance=minimum(camera_distance+((totalclock-camera_clock)<<10),65536);
    camera_clock=totalclock;
    update_sector_z(*vx,*vy,*vz,vsectnum);
    sp->cstat=bakcstat;
}

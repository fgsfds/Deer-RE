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
    long posx;
    long posy;
    long posz;
    long horiz;
    long ohoriz;
    long ohorizoff;
    char gap_22c[12];
    long oposx;
    long oposy;
    long oposz;
    long pyoff;
    long opyoff;
    char gap_24c[16];
    long truefz;
    long truecz;
    char gap_264[4];
    long visibility;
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
struct wall { long x,y;short point2,nextwall,nextsector;char tail[18]; };
struct sector { short wallptr,wallnum;char tail[36]; };
struct sprite { long x,y,z;short cstat,picnum;signed char shade;char gap[7];short sectnum;char tail[18]; };
extern struct wall walls[8192];
extern struct sector sectors[1024];
extern struct sprite sprites[4096];
extern short numsectors,sintable[2048];
void get_zs_of_slope(long,long,long,long *,long *);
#pragma aux get_zs_of_slope modify exact [eax ebx ecx edx]
long inside(long,long,short);
#pragma aux inside modify exact [eax ebx ecx edx]
void update_sector_z(long,long,long,short *);
#pragma aux update_sector_z modify exact [eax ebx ecx edx]
long mulscale16(long,long);
#pragma aux mulscale16 = "imul edx" "shrd eax,edx,16" parm nomemory [eax] [edx] value [eax] modify exact [eax edx];
#define camera_abs(a) ((a)<0?-(a):(a))
#define minimum(a,b) ((a)<(b)?(a):(b))
#define maximum(a,b) ((a)>(b)?(a):(b))
struct hit_state { char prefix[19];long floorz,ceilingz;char tail[44]; };
extern struct hit_state hit_states[4096];
extern short numplayers,pause_on;
extern char overhead_on,show_help;
extern long const_visibility,visibility,yxaspect;
extern const char invalid_player_notice[],null_player_notice[],invalid_sector_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void do_interpolations(long);
#pragma aux do_interpolations modify exact [eax ebx ecx edx]
void restore_interpolations(void);
#pragma aux restore_interpolations modify exact [eax ebx ecx edx]
void set_aspect(long,long);
#pragma aux set_aspect modify exact [eax edx]
void view(struct player *,long *,long *,long *,short *,short,short);
#pragma aux view modify exact [eax ebx ecx edx]
void draw_rooms(long,long,long,short,long,short);
#pragma aux draw_rooms parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
void animate_sprites(long,long,short,long);
#pragma aux animate_sprites modify exact [eax ebx ecx edx]
void draw_masks(void);
#pragma aux draw_masks modify exact [eax ebx ecx edx]
long keep_edi(long);
#pragma aux keep_edi = parm nomemory [edi] value [edi] modify exact [];
long keep_edx(long);
#pragma aux keep_edx = parm nomemory [edx] value [edx] modify exact [];
void display_rooms(short snum,long smoothratio)
{
    long cposx,cposy,cposz,dst,j,fz,cz,hz,lz;
    short sect,cang,k,choriz,tsect;
    struct player *p;
    long tposx,tposy,tposz,dx,dy,thoriz,i;short tang;
    if(snum<0 || snum>=numplayers) {print_notice(invalid_player_notice);return;}
    p=&players[snum];
    if(!p) {print_notice(null_player_notice);return;}
    if(overhead_on==2 || show_help || p->cursectnum==-1) return;
    smoothratio=keep_edx(keep_edi(maximum(smoothratio,0))<65536 ? maximum(smoothratio,0) : 65536);
    if(p->fogtype) p->visibility=const_visibility;
    visibility=p->visibility;
    if(pause_on || players[snum].on_crane>-1) smoothratio=65536;
    sect=p->cursectnum;
    if(sect<0 || sect>=1024) {print_notice(invalid_sector_notice);return;}
    do_interpolations(smoothratio);
    set_aspect(65536,yxaspect);
    cposx=p->oposx+mulscale16(p->posx-p->oposx,smoothratio);
    cposy=p->oposy+mulscale16(p->posy-p->oposy,smoothratio);
    cposz=p->oposz+mulscale16(p->posz-p->oposz,smoothratio);
    cang=p->oang+mulscale16(((p->ang+1024-p->oang)&2047)-1024,smoothratio);
    choriz=p->ohoriz+p->ohorizoff+mulscale16(p->horiz+p->horizoff-p->ohoriz-p->ohorizoff,smoothratio);
    cang+=p->look_ang;
    if(p->newowner>=0) {
        cang=p->ang+p->look_ang;choriz=p->horiz+p->horizoff;
        cposx=p->posx;cposy=p->posy;cposz=p->posz;
        sect=sprites[p->newowner].sectnum;smoothratio=65536L;
    } else if(p->over_shoulder_on==0) cposz+=p->opyoff+mulscale16(p->pyoff-p->opyoff,smoothratio);
    else view(p,&cposx,&cposy,&cposz,&sect,cang,choriz);
    cz=hit_states[p->i].ceilingz;fz=hit_states[p->i].floorz;
    if(p->newowner>=0) choriz=100+sprites[p->newowner].shade;
    else if(p->spritebridge==0) {
        if(cposz<p->truecz+1024) cposz=cz+1024;
        else if(cposz>p->truefz-1024) cposz=fz-1024;
    }
    if(sect>=0) {
        get_zs_of_slope(sect,cposx,cposy,&cz,&fz);
        if(cposz<cz+1024) cposz=cz+1024;
        if(cposz>fz-1024) cposz=fz-1024;
    }
    if(choriz>299) choriz=299;else if(choriz<-99) choriz=-99;
    draw_rooms(cposx,cposy,cposz,cang,choriz,sect);
    animate_sprites(cposx,cposy,cang,smoothratio);draw_masks();restore_interpolations();
}

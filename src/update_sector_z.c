/*
 * Adapted from NBlood/Redneck-Rampage-RE game3.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game3.c
 */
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
void update_sector_z(int x,int y,int z,short *sectnum)
{
    struct wall *wal;int i,j,cz,fz;
    get_zs_of_slope(*sectnum,x,y,&cz,&fz);
    if(z>=cz && z<=fz) if(inside(x,y,*sectnum)!=0) return;
    if(*sectnum>=0 && *sectnum<numsectors) {
        wal=&walls[sectors[*sectnum].wallptr];j=sectors[*sectnum].wallnum;
        do {
            i=wal->nextsector;
            if(i>=0) {
                get_zs_of_slope(i,x,y,&cz,&fz);
                if(z>=cz && z<=fz) if(inside(x,y,(short)i)==1) {*sectnum=i;return;}
            }
            wal++;j--;
        } while(j!=0);
    }
    for(i=numsectors-1;i>=0;i--) {
        get_zs_of_slope(i,x,y,&cz,&fz);
        if(z>=cz && z<=fz) if(inside(x,y,(short)i)==1) {*sectnum=i;return;}
    }
    *sectnum=-1;
}

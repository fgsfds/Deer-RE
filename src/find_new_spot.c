/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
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
extern struct sprite sprites[4096];
extern struct sector sectors[1024];
extern const char trace1[],trace2[],trace3[],trace4[];
void trace_sprite_index(short,const char *);
#pragma aux trace_sprite_index modify exact [eax]
void trace_sprite(struct sprite *,const char *);
#pragma aux trace_sprite modify exact [eax]
void trace_sector_index(short,const char *);
#pragma aux trace_sector_index modify exact [eax]
void trace_sector(struct sector *,const char *);
#pragma aux trace_sector modify exact [eax]
int random_spot(int *,int *,short *);
#pragma aux random_spot modify exact [eax ebx edx]
void set_sprite(short,int,int,int);
#pragma aux set_sprite modify exact [eax ebx ecx edx]
int engine_change_sector(short,short);
#pragma aux engine_change_sector modify exact [eax edx]
struct sprite *keep_sprite(struct sprite *);
#pragma aux keep_sprite = parm nomemory [ecx] value [ecx] modify exact [];
/* A zero-byte identity retains the sprite pointer register. A 12-byte guard
 * preserves independent address/argument setup order. The original sector
 * pointer comparisons and sector-index Z argument are deliberate matches. */
int find_new_spot(short i) {
    int x=0,y=0;
    short sect=0;
    struct sprite *s;
    struct sector *q;
    trace_sprite_index(i,trace1);
    s=keep_sprite(&sprites[i]);
    trace_sprite(s,trace2);
    if(!random_spot(&x,&y,&sect)) return 0;
    trace_sector_index(sect,trace3);
    trace_sector(&sectors[sect],trace4);
    q=&sectors[sect];
    if(q==(struct sector *)2000 || q==(struct sector *)2001) return 0;
    switch(s->picnum) {
        case 0x1351:
        case 0x1603:
        case 0x1a02:
        if(q->hitag) return 0;
        break;
        case 0x10a4:
        if(q->hitag) return 0;
        break;
    }
    set_sprite(i,x,y,sect);
    engine_change_sector(i,sect);
    if(s->picnum==0x10a4) s->z=-307200;
    else s->z=q->floorz;
    return 1;
}

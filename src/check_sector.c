/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct sector {
 short wallptr,wallnum;int ceilingz,floorz;short ceilingstat,floorstat;
 short ceilingpicnum,ceilingheinum;signed char ceilingshade;unsigned char ceilingpal,ceilingxpanning,ceilingypanning;
 short floorpicnum,floorheinum;signed char floorshade;unsigned char floorpal,floorxpanning,floorypanning;
 char visibility,filler;short lotag,hitag,extra;
};
extern struct sector sectors[1024];
extern const char trace1[],trace2[];
void trace_sector_index(short,const char *);
#pragma aux trace_sector_index modify exact [eax]
void trace_sector(struct sector *,const char *);
#pragma aux trace_sector modify exact [eax]
int check_sector(short i) {
    trace_sector_index(i,trace1);
    trace_sector(&sectors[i],trace2);
    return sectors[i].hitag==2001;
}

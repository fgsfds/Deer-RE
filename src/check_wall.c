/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct wall {int x,y;short point2,nextwall,nextsector,cstat,picnum,overpicnum;char tail[12];};
extern struct wall walls[8192];
extern const char trace1[],trace2[];
void trace_wall_index(short,const char *);
#pragma aux trace_wall_index modify exact [eax]
void trace_wall(struct wall *,const char *);
#pragma aux trace_wall modify exact [eax]
int check_wall(short i) {
    trace_wall_index(i,trace1);
    trace_wall(&walls[i],trace2);
    switch(walls[i].picnum) {
        case 1182:
        case 1183:
        case 1184:
        case 1185:
        case 2347:
        case 3802:
        case 3803:
        case 7870:
        case 7871:
        case 7872:
        return 1;
        default:
        return 0;
    }
}

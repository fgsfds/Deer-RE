/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct wall {int x,y;short point2,nextwall,nextsector,cstat,picnum,overpicnum;char tail[12];};
extern struct wall walls[8192];
extern const char context_text[];
void trace_wall_index(short,const char *);
#pragma aux trace_wall_index modify exact [eax]
short get_angle(int,int);
#pragma aux get_angle modify exact [eax edx]
/* Snapshot both endpoints before forming the perpendicular angle. */
short wall_normal(int i) {
    int x,y,nx,ny;
    trace_wall_index(i,context_text);
    x=walls[i].x;
    y=walls[i].y;
    i=walls[i].point2;
    nx=walls[i].x;
    ny=walls[i].y;
    return (get_angle(nx-x,ny-y)+512)&2047;
}

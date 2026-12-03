/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct sprite {int x,y,z;short cstat,picnum;signed char shade;unsigned char pal,clipdist,filler;unsigned char xrepeat,yrepeat;signed char xoffset,yoffset;short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra;};
extern struct sprite sprites[4096];
int is_hunt_prop(int i) {
    if(i<0 || i>=4096) return 0;
    switch(sprites[i].picnum) {
        case 0xa2b:
        case 0xbae:
        case 0x3d0:
        case 0x3d1:
        return 1;
        default:
        return 0;
    }
}

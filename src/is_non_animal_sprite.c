/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct sprite {int x,y,z;short cstat,picnum;signed char shade;unsigned char pal,clipdist,filler;unsigned char xrepeat,yrepeat;signed char xoffset,yoffset;short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra;};
extern struct sprite sprites[4096];
int is_non_animal_sprite(short i) {
    if(i<0 || i>=4096) return 0;
    switch(sprites[i].picnum) {
        case 0x1351:
        case 0x1603:
        case 0x1a02:
        case 0x434:
        case 0x10a4:
        return 0;
        default:
        return 1;
    }
}

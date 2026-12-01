/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct sprite {
    int x,y,z;short cstat,picnum;signed char shade;unsigned char pal,clipdist,filler;
    unsigned char xrepeat,yrepeat;signed char xoffset,yoffset;
    short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra;
};
extern struct sprite sprites[4096];
struct sprite *base_ax(struct sprite *);
#pragma aux base_ax = parm nomemory [eax] value [eax] modify exact [];
/* The zero-byte identity keeps the runtime end-pointer calculation.
 * sectnum and statnum are deliberately preserved by the original loop. */
void clear_sprites(void) {
    struct sprite *s=base_ax(sprites),*end=s+4096;
    do {
        s->x=0;
        s->y=0;
        s->z=0;
        s->cstat=0;
        s->picnum=0;
        s->shade=0;
        s->pal=0;
        s->clipdist=0;
        s->filler=0;
        s->xrepeat=0;
        s->yrepeat=0;
        s->xoffset=0;
        s->yoffset=0;
        s->ang=0;
        s->owner=0;
        s->xvel=0;
        s->yvel=0;
        s->zvel=0;
        s->lotag=0;
        s->hitag=0;
        s->extra=0;
        s++;
    }
    while(s!=end);
}

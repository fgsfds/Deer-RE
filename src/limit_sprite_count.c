/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct sprite {int x,y,z;short cstat,picnum;signed char shade;unsigned char pal,clipdist,filler;unsigned char xrepeat,yrepeat;signed char xoffset,yoffset;short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra;};
extern struct sprite sprites[4096];
extern const char trace1[];
int game_random(void);
#pragma aux game_random modify exact [eax]
void trace_sprite_index(short,const char *);
#pragma aux trace_sprite_index modify exact [eax]
void delete_sprite(int);
#pragma aux delete_sprite modify exact [eax]
/* The original scan alternates descending and ascending deletion passes.
 * Every deletion index is in 0..4095 and is passed in the full EAX register. */
void limit_sprite_count(short pic,unsigned maximum) {
    unsigned i,j,count;
    int direction=0;
    for(;;) {
        count=0;
        for(i=0;i<4096;i++) if(sprites[i].picnum==pic) count++;
        if(count<=maximum) return;
        for(i=0;i<4096;i++) {
            if(direction==0) j=4095-i;
            else j=i;
            trace_sprite_index((short)j,trace1);
            if(sprites[j].picnum==pic && game_random()%256<32) {
                sprites[j].picnum=0;
                count--;
                delete_sprite(j);
                if(count<=maximum) return;
            }
        }
        if(direction==0) direction=1;
        else direction=0;
    }
}

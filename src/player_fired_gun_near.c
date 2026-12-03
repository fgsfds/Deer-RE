/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct sprite {int x,y,z;short cstat,picnum;signed char shade;unsigned char pal,clipdist,filler;unsigned char xrepeat,yrepeat;signed char xoffset,yoffset;short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra;};
struct player {char prefix[0x214];int posx,posy;char gap[0xdc];short i;char tail[0x329];};
struct sound_state {char *pointer;unsigned char lock;int reserved,count;};
extern struct sound_state sounds[500];
extern const char trace1[],trace2[];
void trace_player_index(short,const char *);
#pragma aux trace_player_index modify exact [eax]
void trace_sprite(struct sprite *,const char *);
#pragma aux trace_sprite modify exact [eax]
/* The original switch deliberately falls through the later animal cases. */
int player_fired_gun_near(struct sprite *s,short player) {
    trace_sprite(s,trace1);
    trace_player_index(player,trace2);
    switch(s->picnum) {
        case 0x10a4:
        if(sounds[41].count) return 1;
        case 0x1603:
        if(sounds[40].count) return 1;
        case 0x1351:
        if(sounds[42].count) return 1;
        case 0x1a02:
        if(sounds[43].count) return 1;
    }
    return 0;
}

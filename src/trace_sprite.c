/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct sprite {
    int x,y,z;short cstat,picnum;signed char shade;unsigned char pal,clipdist,filler;
    unsigned char xrepeat,yrepeat;signed char xoffset,yoffset;
    short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra;
};
extern const char error_text[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
void trace_sprite(struct sprite *,const char *);
#pragma aux trace_sprite modify exact [eax]
void trace_sprite(struct sprite * index,const char *text) {
    if(!index) {
        print_notice(text);
        game_exit(error_text);
    }
}

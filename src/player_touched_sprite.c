/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct sprite {int x,y,z;short cstat,picnum;signed char shade;unsigned char pal,clipdist,filler;unsigned char xrepeat,yrepeat;signed char xoffset,yoffset;short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra;};
struct player {char prefix[0x214];int posx,posy;char gap[0xdc];short i;char tail[0x329];};
struct sound_state {char *pointer;unsigned char lock;int reserved,count;};
extern struct player players[16];
extern struct sound_state sounds[500];
extern const char trace1[],trace2[];
void trace_player_index(short,const char *);
#pragma aux trace_player_index modify exact [eax]
void trace_sprite(struct sprite *,const char *);
#pragma aux trace_sprite modify exact [eax]
/* Original absolute-value kernel; counted as inline assembly. */
int hunt_abs(int);
#pragma aux hunt_abs = "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [eax] value [eax] modify exact [eax];
int player_touched_sprite(struct sprite *s,short player) {
    int dx,dy;
    trace_sprite(s,trace1);
    trace_player_index(player,trace2);
    if(sounds[2].count) return 1;
    if(sounds[4].count) return 1;
    if(sounds[6].count) return 1;
    if(sounds[8].count) {
        dx=hunt_abs(players[player].posx-s->x);
        dy=hunt_abs(players[player].posy-s->y);
        if(dx+dy<0x5a00) return 1;
    }
    return 0;
}

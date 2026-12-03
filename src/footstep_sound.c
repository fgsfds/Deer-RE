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
int footstep_sound(struct sprite *s,short player) {
    int dx,dy,distance;
    trace_sprite(s,trace1);
    trace_player_index(player,trace2);
    dx=hunt_abs(players[player].posx-s->x);
    dy=hunt_abs(players[player].posy-s->y);
    distance=dx+dy;
    if(sounds[1].count && distance<0x5a00) return 1;
    if(sounds[2].count) return 1;
    if(sounds[3].count && distance<0x5a00) return 1;
    if(sounds[4].count) return 1;
    if(sounds[5].count && distance<0x5a00) return 1;
    if(sounds[6].count) return 1;
    if(sounds[7].count && distance<0x5a00) return 1;
    if(sounds[8].count && distance<0x5a00) return 1;
    if(sounds[56].count && distance<0x5a00) return 1;
    if(sounds[57].count && distance<0x5a00) return 1;
    if(sounds[58].count && distance<0x5a00) return 1;
    if(sounds[59].count && distance<0x5a00) return 1;
    if(sounds[25].count && distance<0x5400) return 1;
    if(sounds[11].count && distance<0x2a00) return 1;
    if(sounds[9].count && distance<0x3c00) return 1;
    if(sounds[10].count && distance<0x7800) return 1;
    if(sounds[12].count && distance<0x4e00) return 1;
    if(sounds[15].count && distance<0x2a00) return 1;
    if(sounds[13].count && distance<0x3c00) return 1;
    if(sounds[14].count && distance<0x7800) return 1;
    if(sounds[16].count && distance<0x4e00) return 1;
    if(sounds[19].count && distance<0x2a00) return 1;
    if(sounds[17].count && distance<0x3c00) return 1;
    if(sounds[18].count && distance<0x7800) return 1;
    if(sounds[20].count && distance<0x4e00) return 1;
    if(sounds[23].count && distance<0x2a00) return 1;
    if(sounds[21].count && distance<0x3c00) return 1;
    if(sounds[22].count && distance<0x7800) return 1;
    if(sounds[24].count && distance<0x4e00) return 1;
    if(sounds[81].count && distance<0x3c00) return 1;
    if(sounds[80].count && distance<0x7800) return 1;
    if(sounds[41].count && distance<0x5a00) return 1;
    if(sounds[40].count && distance<0x5a00) return 1;
    if(sounds[42].count && distance<0x5a00) return 1;
    if(sounds[43].count && distance<0x5a00) return 1;
    if(sounds[88].count && distance<0x2a00) return 1;
    if(sounds[89].count && distance<0x3c00) return 1;
    if(sounds[90].count && distance<0x5a00) return 1;
    if(sounds[27].count && distance<0x7800) return 1;
    if(sounds[36].count && distance<0x7800) return 1;
    if(sounds[30].count && distance<0x7800) return 1;
    if(sounds[33].count && distance<0x7800) return 1;
    return 0;
}

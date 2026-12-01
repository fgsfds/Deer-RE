/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct sprite {int x,y,z;short cstat,picnum;signed char shade;unsigned char pal,clipdist,filler;unsigned char xrepeat,yrepeat;signed char xoffset,yoffset;short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra;};
struct player {char prefix[0x214];int posx,posy;char gap[0xdc];short i;char tail[0x325];int mode;};
struct sound_state {char *pointer;unsigned char lock;int reserved,count;};
extern struct sprite sprites[4096];
extern struct player players[16];
extern struct sound_state sounds[500];
extern const char trace1[],trace2[];
void trace_player_index(short,const char *);
#pragma aux trace_player_index modify exact [eax]
void trace_sprite(struct sprite *,const char *);
#pragma aux trace_sprite modify exact [eax]
int sprite_sound(unsigned short,short);
#pragma aux sprite_sound modify exact [eax edx]
extern int level;
extern const char trace3[],trace4[];
void trace_player(struct player *,const char *);
#pragma aux trace_player modify exact [eax]
void trace_sprite_index(short,const char *);
#pragma aux trace_sprite_index modify exact [eax]
int is_blocking_sprite(short);
#pragma aux is_blocking_sprite modify exact [eax]
short sprite_index_ax(short);
#pragma aux sprite_index_ax = parm nomemory [ax] value [ax] modify exact [];
/* The zero-byte AX identity retains the original short sprite-index load. */
void animal_call_sound(short i,short player) {
    trace_player_index(player,trace1);
    trace_player(&players[player],trace2);
    trace_sprite_index(i,trace3);
    trace_sprite(&sprites[i],trace4);
    if(is_blocking_sprite(i)) switch(level) {
        case 0:
        if(!sounds[12].count) sprite_sound(12,sprite_index_ax(players[player].i));
        break;
        case 1:
        if(!sounds[16].count) sprite_sound(16,sprite_index_ax(players[player].i));
        break;
        case 2:
        if(!sounds[20].count) sprite_sound(20,sprite_index_ax(players[player].i));
        break;
        case 3:
        if(!sounds[24].count) sprite_sound(24,sprite_index_ax(players[player].i));
        break;
    }
}

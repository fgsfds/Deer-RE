/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct player {char prefix[0x214];int posx,posy;char gap[0xdc];short i;char tail[0x329];};
extern struct player players[16];
extern short view_player;
extern int ambient_sound;
extern const char trace1[];
void trace_player_index(short,const char *);
#pragma aux trace_player_index modify exact [eax]
void play_sound(short);
#pragma aux play_sound modify exact [eax]
int sprite_sound(unsigned short,short);
#pragma aux sprite_sound modify exact [eax edx]
short sprite_index_ax(short);
#pragma aux sprite_index_ax = parm nomemory [ax] value [ax] modify exact [];
void player_made_sound(int);
#pragma aux player_made_sound modify exact [eax]
void player_made_sound(int type) {
    trace_player_index(view_player,trace1);
    switch(type) {
        case 0:
        sprite_sound(83,sprite_index_ax(players[view_player].i));
        ambient_sound=83;
        break;
        case 1:
        play_sound(84);
        ambient_sound=84;
        break;
        case 2:
        play_sound(85);
        ambient_sound=85;
        break;
        default:
        ambient_sound=0;
    }
}

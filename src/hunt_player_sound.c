/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct player {char prefix[0x214];int posx,posy;char gap[0xdc];short i;char tail[0x329];};
extern struct player players[16];
extern short view_player;
int sprite_sound(unsigned short,short);
#pragma aux sprite_sound modify exact [eax edx]
short sprite_index_dx(short);
#pragma aux sprite_index_dx = parm nomemory [dx] value [dx] modify exact [];
void hunt_player_sound(unsigned short number) {
    sprite_sound(number,sprite_index_dx(players[view_player].i));
}

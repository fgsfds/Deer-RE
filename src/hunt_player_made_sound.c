/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
void player_made_sound(int);
#pragma aux player_made_sound modify exact [eax]
void hunt_player_made_sound(int type) {
    player_made_sound(type);
}

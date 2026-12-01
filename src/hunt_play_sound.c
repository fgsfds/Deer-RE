/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
void play_sound(short);
#pragma aux play_sound modify exact [eax]
void hunt_play_sound(short number) {
    play_sound(number);
}

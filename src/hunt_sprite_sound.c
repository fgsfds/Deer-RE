/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
int sprite_sound(unsigned short,short);
#pragma aux sprite_sound modify exact [eax edx]
void hunt_sprite_sound(unsigned short number,short index) {
    sprite_sound(number,index);
}

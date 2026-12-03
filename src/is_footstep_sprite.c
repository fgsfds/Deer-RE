/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */

int is_footstep_sprite(unsigned short pic) {
    switch(pic) {
        case 998:
        case 999:
        case 1007:
        case 1008:
        return 1;
        default:
        return 0;
    }
}

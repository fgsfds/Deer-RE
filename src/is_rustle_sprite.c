/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */

int is_rustle_sprite(unsigned short pic) {
    switch(pic) {
        case 981:
        case 982:
        return 1;
        default:
        return 0;
    }
}

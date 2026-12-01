/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern int hunt_pause;
void toggle_hunt_pause(void) {
    *(unsigned char *)&hunt_pause^=1;
}

/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
void debug_abort(const char *text) {
    game_exit(text);
}

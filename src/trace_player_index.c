/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern short connecthead,connectpoint2[16];
extern const char error_text[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
void trace_player_index(short index,const char *text) {
    int i;
    for(i=connecthead;i>=0;i=connectpoint2[i]) if(i==index) return;
    print_notice(text);
    game_exit(error_text);
}

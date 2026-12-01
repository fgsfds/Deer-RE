/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern short numwalls;
extern const char error_text[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
void trace_wall_index(short,const char *);
#pragma aux trace_wall_index modify exact [eax]
void trace_wall_index(short index,const char *text) {
    if(index<0 || index>=numwalls) {
        print_notice(text);
        game_exit(error_text);
    }
}

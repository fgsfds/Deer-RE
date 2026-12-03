/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct player {char prefix[0x214];int posx,posy,posz,horiz;char gap224[0x70];short ang;char tail[0x38d];};
extern const char error_text[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
void trace_player(struct player * index,const char *text) {
    if(!index) {
        print_notice(text);
        game_exit(error_text);
    }
}

/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct player {char prefix[0x214];int posx,posy;char gap[0xdc];short i;char tail[0x329];};
struct sound_state {char *pointer;unsigned char lock;int reserved,count;};
extern struct player players[16];
extern struct sound_state sounds[500];
extern short view_player;
extern int ambient_sound;
extern const char trace1[],notice_text[];
void trace_player_index(short,const char *);
#pragma aux trace_player_index modify exact [eax]
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int sprite_sound(unsigned short,short);
#pragma aux sprite_sound modify exact [eax edx]
short sprite_index_ax(short);
#pragma aux sprite_index_ax = parm nomemory [ax] value [ax] modify exact [];
unsigned short ambient_number_bx(unsigned short);
#pragma aux ambient_number_bx = parm nomemory [bx] value [bx] modify exact [];
void ambient_loop(void) {
    trace_player_index(view_player,trace1);
    if(ambient_sound) {
        if(ambient_sound<0 || ambient_sound>500) print_notice(notice_text);
        else if(!sounds[ambient_sound].count) sprite_sound(ambient_number_bx((unsigned short)ambient_sound),sprite_index_ax(players[view_player].i));
    }
}

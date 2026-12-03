/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern int totalclock,last_ambient_clock;
int game_random(void);
#pragma aux game_random modify exact [eax]
void play_sound(short);
#pragma aux play_sound modify exact [eax]
int random_ambient_call(void) {
    int number;
    if(totalclock-last_ambient_clock<200) return 0;
    if((game_random()&127)!=64) return 0;
    last_ambient_clock=totalclock;
    number=game_random()%15;
    play_sound((short)(number+60));
    return number+60;
}

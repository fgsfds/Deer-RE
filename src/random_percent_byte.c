/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
int game_random(void);
#pragma aux game_random modify exact [eax]
char random_percent_byte(int x,int percent) {
    int divisor=x*percent/100;
    return (game_random()%divisor)%256;
}

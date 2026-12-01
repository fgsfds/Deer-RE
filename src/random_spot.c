/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern short numsectors;
int game_random(void);
#pragma aux game_random modify exact [eax]
int inside(int,int,short);
#pragma aux inside modify exact [eax ebx edx]
int random_spot(int *,int *,short *);
#pragma aux random_spot modify exact [eax ebx edx]
int keep_si(int);
#pragma aux keep_si = parm nomemory [esi] value [esi] modify exact [];
int keep_di(int);
#pragma aux keep_di = parm nomemory [edi] value [edi] modify exact [];
/* Zero-byte identities retain the original coordinate registers. Two guards
 * consistently rename three parameter stack slots (22 guarded bytes).
 * Only the low eleven RNG bits are consumed. */
int random_spot(int *x,int *y,short *sect) {
    short tries,s;
    int py,px;
    if(numsectors<0 || numsectors>=1024) return 0;
    for(tries=0;tries<32;tries++) {
        px=keep_si((game_random()&2047)+1)*100-102400;
        py=keep_di((game_random()&2047)+1)*100-102400;
        for(s=0;s<numsectors;s++) if(inside(px,py,s)) {
            *x=px;
            *y=py;
            *sect=s;
            return 1;
        }
    }
    return 0;
}

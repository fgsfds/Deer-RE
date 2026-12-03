/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char keepaway_long_is_32[(sizeof(long)==4)?1:-1];
typedef struct {long x1,y1,x2,y2;} ClipLine;
typedef char keepaway_clip_line_is_16[(sizeof(ClipLine)==16)?1:-1];
extern ClipLine clipit[];
long ksgn(long);
#pragma aux ksgn = "add ebx,ebx" "sbb eax,eax" "cmp eax,ebx" "adc al,0" parm nomemory [ebx] value [eax] modify exact [eax ebx]
long klabs(long);
#pragma aux klabs = "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [eax] value [eax] modify exact [eax]
void keepaway(long *x,long *y,long w);
#pragma aux keepaway parm [eax][edx][ebx] modify exact [eax ebx edx]
void keepaway(long *x,long *y,long w)
{
    long dx,dy,ox,oy,x1,y1;char first;
    x1=clipit[w].x1;dx=clipit[w].x2-x1;
    y1=clipit[w].y1;dy=clipit[w].y2-y1;
    ox=ksgn(-dy);oy=ksgn(dx);
    first=(klabs(dx)<=klabs(dy));
    for(;;) {
        if(dx*(*y-y1)>(*x-x1)*dy) return;
        if(first==0) *x+=ox;else *y+=oy;
        first^=1;
    }
}

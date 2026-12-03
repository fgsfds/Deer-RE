/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
extern short numpalookups;
#define palette_count ((*(long *)((char *)&numpalookups-2))>>16)
#define min(a,b) (((a)<(b))?(a):(b))
#define max(a,b) (((a)>(b))?(a):(b))
long getpalookup(long davis,long dashade);
#pragma aux getpalookup parm [eax][edx] modify exact [eax]
long getpalookup(long davis,long dashade)
{
    return min(max(dashade+(davis>>8),0),palette_count-1);
}

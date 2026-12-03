/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char mirror_long_is_32[(sizeof(long)==4)?1:-1];
#pragma pack(push,1)
typedef struct {
 long x,y;
 short point2,nextwall,nextsector,cstat,picnum,overpicnum;
 signed char shade;
 char pal,xrepeat,yrepeat,xpanning,ypanning;
 short lotag,hitag,extra;
} walltype;
#pragma pack(pop)
typedef char mirror_wall_is_32[(sizeof(walltype)==32)?1:-1];
extern walltype wall[];
extern char inpreparemirror;
#define wide_short(v) (*(long *)((char *)&(v)-2)>>16)
#define point2_value(i) (*(long *)((char *)&wall[(i)].point2-2)>>16)
long getangle(long,long);
#pragma aux getangle parm [eax][edx] value [eax] modify exact [eax edx]
long scale(long,long,long);
#pragma aux scale = "imul edx" "idiv ecx" parm nomemory [eax][edx][ecx] value [eax] modify exact [eax edx]
/* Carry the angle as the caller's DWORD; only its low 11 bits survive.
 * Native exits share 0x4485b (POP EBP/EDI/ESI; RET 24). */
void preparemirror(long,long,long,long,long,short,short,long *,long *,short *);
#pragma aux preparemirror parm [eax][edx][ebx][ecx] modify exact [eax ebx ecx edx]
void preparemirror(long dax, long day, long daz, long daang, long dahoriz, short dawall, short dasector, long *tposx, long *tposy, short *tang)
{
	long i, j, x, y, dx, dy;

	x = wall[wide_short(dawall)].x; dx = wall[point2_value(wide_short(dawall))].x-x;
	y = wall[wide_short(dawall)].y; dy = wall[point2_value(wide_short(dawall))].y-y;
	j = dx*dx + dy*dy; if (j == 0) return;
	i = (((dax-x)*dx + (day-y)*dy)<<1);
	/* A second scale fault leaves tposx committed. */
	*tposx = (x<<1) + scale(dx,i,j) - dax;
	*tposy = (y<<1) + scale(dy,i,j) - day;
	*tang = (((getangle(dx,dy)<<1)-daang)&2047);

	inpreparemirror = 1;
}

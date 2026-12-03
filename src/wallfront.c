/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
#pragma pack(push,1)
typedef struct
{
	short wallptr, wallnum;
	long ceilingz, floorz;
	short ceilingstat, floorstat;
	short ceilingpicnum, ceilingheinum;
	signed char ceilingshade;
	char ceilingpal, ceilingxpanning, ceilingypanning;
	short floorpicnum, floorheinum;
	signed char floorshade;
	char floorpal, floorxpanning, floorypanning;
	char visibility, filler;
	short lotag, hitag, extra;
} sectortype;
typedef struct
{
	long x, y;
	short point2, nextwall, nextsector, cstat;
	short picnum, overpicnum;
	signed char shade;
	char pal, xrepeat, yrepeat, xpanning, ypanning;
	short lotag, hitag, extra;
} walltype;
#pragma pack(pop)
typedef char slope_sector_size_is_40[(sizeof(sectortype)==40)?1:-1];
typedef char slope_wall_size_is_32[(sizeof(walltype)==32)?1:-1];
extern sectortype sector[];
extern walltype wall[];
typedef char visibility_long_is_32[(sizeof(long)==4)?1:-1];
extern short clipsectorlist[],thewall[],bunchfirst[],bunchlast[],p2[];
extern long xb1[],xb2[],globalposx,globalposy;
#define visibility_short(v) ((*(long *)((char *)&(v)-2))>>16)
void getzsofslope(short,long,long,long *,long *);
#pragma aux getzsofslope modify exact [eax ebx ecx edx]
int wallfront(long,long);
#pragma aux wallfront modify exact [eax edx]
int wallfront (long l1, long l2);
#pragma aux wallfront modify exact [eax edx]
#pragma aux dmulscale2 =\
	"imul edx",\
	"mov ebx, eax",\
	"mov eax, esi",\
	"mov esi, edx",\
	"imul edi",\
	"add eax, ebx",\
	"adc edx, esi",\
	"shrd eax, edx, 2",\
	parm nomemory [eax][edx][esi][edi]\
	modify exact [eax ebx edx esi]\

int wallfront (long l1, long l2)
{
	walltype *wal;
	long x11, y11, x21, y21, x12, y12, x22, y22, dx, dy, t1, t2;

	wal = &wall[visibility_short(thewall[l1])]; x11 = wal->x; y11 = wal->y;
	wal = &wall[visibility_short(wal->point2)]; x21 = wal->x; y21 = wal->y;
	wal = &wall[visibility_short(thewall[l2])]; x12 = wal->x; y12 = wal->y;
	wal = &wall[visibility_short(wal->point2)]; x22 = wal->x; y22 = wal->y;

	dx = x21-x11; dy = y21-y11;
	t1 = dmulscale2(x12-x11,dy,-dx,y12-y11);
	t2 = dmulscale2(x22-x11,dy,-dx,y22-y11);
	if (t1 == 0) { t1 = t2; if (t1 == 0) return(-1); }
	if (t2 == 0) t2 = t1;
	if ((t1^t2) >= 0)
	{
		t2 = dmulscale2(globalposx-x11,dy,-dx,globalposy-y11);
		return((t2^t1) >= 0);
	}

	dx = x22-x12; dy = y22-y12;
	t1 = dmulscale2(x11-x12,dy,-dx,y11-y12);
	t2 = dmulscale2(x21-x12,dy,-dx,y21-y12);
	if (t1 == 0) { t1 = t2; if (t1 == 0) return(-1); }
	if (t2 == 0) t2 = t1;
	if ((t1^t2) >= 0)
	{
		t2 = dmulscale2(globalposx-x12,dy,-dx,globalposy-y12);
		return((t2^t1) < 0);
	}
	return(-2);
}

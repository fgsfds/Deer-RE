/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
/* Preserve original DWORD reads and signed high-half extraction, including
 * the stack sector temporary in setsprite. These are ordinary C operations. */
#define wide_field(a,i,f) ((*(long *)((char *)&(a)[i].f-2))>>16)
#define wide_value(v) ((*(long *)((char *)&(v)-2))>>16)
#define wide_pointer(p,f) ((*(long *)((char *)&(p)->f-2))>>16)
#define MAXWALLS 8192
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
typedef struct
{
	long x, y, z;
	short cstat, picnum;
	signed char shade;
	char pal, clipdist, filler;
	unsigned char xrepeat, yrepeat;
	signed char xoffset, yoffset;
	short sectnum, statnum;
	short ang, owner, xvel, yvel, zvel;
	short lotag, hitag, extra;
} spritetype;
#pragma pack(pop)
extern sectortype sector[];
extern walltype wall[];
extern spritetype sprite[];
extern short numsectors;
typedef char sector_size_is_40[(sizeof(sectortype)==40)?1:-1];
typedef char wall_size_is_32[(sizeof(walltype)==32)?1:-1];
typedef char sprite_size_is_44[(sizeof(spritetype)==44)?1:-1];
long inside(long,long,short);
#pragma aux inside modify exact [eax ebx edx]
long changespritesect(short,short);
#pragma aux changespritesect modify exact [eax]
void updatesector(long,long,short *);
#pragma aux updatesector modify exact [eax ebx edx]
long lastwall(short);
#pragma aux lastwall modify exact [eax]
long setsprite(short spritenum, long newx, long newy, long newz);
#pragma aux setsprite modify exact [eax ebx ecx edx]
long setsprite(short spritenum, long newx, long newy, long newz)
{
	short bad, j, tempsectnum;

	sprite[spritenum].x = newx;
	sprite[spritenum].y = newy;
	sprite[spritenum].z = newz;

	tempsectnum = sprite[spritenum].sectnum;
	updatesector(newx,newy,&tempsectnum);
	if (tempsectnum < 0)
		return(-1);
	if (wide_value(tempsectnum) != wide_field(sprite,spritenum,sectnum))
		changespritesect(spritenum,tempsectnum);

	return(0);
}

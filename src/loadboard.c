/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
/* Preserve the original signed high-half loads of packed engine fields. */
#define board_count(v) ((*(long *)((char *)&(v)-2))>>16)
#define board_sprite_field(i,f) ((*(long *)((char *)&sprite[i].f-2))>>16)
typedef char board_long_is_32[(sizeof(long)==4)?1:-1];
typedef char board_char_is_unsigned[(((char)255)==255)?1:-1];

#define MAXSECTORS 1024
#define MAXSPRITES 4096
#define MAXWALLS 8192
#define MAXSTATUS 1024
#define O_BINARY 0x200
#define O_TRUNC 0x40
#define O_CREAT 0x20
#define O_WRONLY 1
#define S_IWRITE 0x80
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
typedef char board_sector_size_is_40[(sizeof(sectortype)==40)?1:-1];
typedef char board_wall_size_is_32[(sizeof(walltype)==32)?1:-1];
typedef char board_sprite_size_is_44[(sizeof(spritetype)==44)?1:-1];
extern sectortype sector[];
extern walltype wall[];
extern spritetype sprite[];
extern short numsectors,numwalls,headspritestat[],nextspritestat[];
extern long mapversion;
extern char show2dsector[],show2dsprite[],show2dwall[];
void *memset(void *,int,unsigned long);
#pragma intrinsic(memset)
unsigned long engine_strlen(const char *);
#pragma aux engine_strlen modify exact [eax]
long __cdecl engine_open(const char *,int,...);
#pragma aux (__cdecl) engine_open modify exact [eax]
long engine_write(long,const void *,unsigned long);
#pragma aux engine_write modify exact [eax ebx edx]
long engine_close(long);
#pragma aux engine_close modify exact [eax]
/* The original caller promotes its 0/1 search flag; kopen4load consumes DL. */
long board_open_group(char *,long);
#pragma aux board_open_group modify exact [eax edx]
long kread(long,void *,long);
#pragma aux kread modify exact [eax ebx edx]
void kclose(long);
#pragma aux kclose modify exact [eax]
void initspritelists(void);
#pragma aux initspritelists modify exact [eax]
long insertsprite(short,short);
#pragma aux insertsprite modify exact [eax]
void updatesector(long,long,short *);
#pragma aux updatesector modify exact [eax ebx edx]
long loadboard(char *,long *,long *,long *,short *,short *);
#pragma aux loadboard modify exact [eax ebx ecx edx]
long loadboard(char *filename, long *daposx, long *daposy, long *daposz,
			 short *daang, short *dacursectnum)
{
	short fil, i, numsprites;

	i = engine_strlen(filename)-1;
	if (filename[i] == 255) { filename[i] = 0; i = 1; } else i = 0;
	if ((fil = board_open_group(filename,i)) == -1)
		{ mapversion = 7L; return(-1); }

	kread(fil,&mapversion,4);
	if (mapversion != 7L) return(-1);

	initspritelists();

	memset(show2dsector,0,128);
	memset(show2dsprite,0,512);
	memset(show2dwall,0,1024);

	kread(fil,daposx,4);
	kread(fil,daposy,4);
	kread(fil,daposz,4);
	kread(fil,daang,2);
	kread(fil,dacursectnum,2);

	kread(fil,&numsectors,2);
	kread(fil,&sector[0],sizeof(sectortype)*board_count(numsectors));

	kread(fil,&numwalls,2);
	kread(fil,&wall[0],sizeof(walltype)*board_count(numwalls));

	kread(fil,&numsprites,2);
	kread(fil,&sprite[0],sizeof(spritetype)*numsprites);

	for(i=0;i<numsprites;i++)
		insertsprite(board_sprite_field(i,sectnum),board_sprite_field(i,statnum));

		//Must be after loading sectors, etc!
	updatesector(*daposx,*daposy,dacursectnum);

	kclose(fil);
	return(0);
}

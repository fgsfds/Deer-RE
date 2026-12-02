/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
/* Preserve the original signed high-half loads of packed engine fields. */
#define board_count(v) ((*(long *)((char *)&(v)-2))>>16)
#define board_sprite_field(i,f) ((*(long *)((char *)&sprite[i].f-2))>>16)
typedef char board_long_is_32[(sizeof(long)==4)?1:-1];
typedef char board_char_is_unsigned[(((char)255)==255)?1:-1];

/* Spell out the original arithmetic for a 44-byte sprite stride. */
#define board_sprite_bytes(i) ((((((long)i<<2)-i)<<2)-i)<<2)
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
long kopen4load(char *,char);
#pragma aux kopen4load modify exact [eax edx]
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
long saveboard(char *,long *,long *,long *,short *,short *);
#pragma aux saveboard modify exact [eax ebx ecx edx]
long saveboard(char *filename, long *daposx, long *daposy, long *daposz,
			 short *daang, short *dacursectnum)
{
	short fil, i, j, numsprites;

	if ((fil = engine_open(filename,O_BINARY|O_TRUNC|O_CREAT|O_WRONLY,S_IWRITE)) == -1)
		return(-1);
	engine_write(fil,&mapversion,4);

	engine_write(fil,daposx,4);
	engine_write(fil,daposy,4);
	engine_write(fil,daposz,4);
	engine_write(fil,daang,2);
	engine_write(fil,dacursectnum,2);

	engine_write(fil,&numsectors,2);
	engine_write(fil,&sector[0],sizeof(sectortype)*board_count(numsectors));

	engine_write(fil,&numwalls,2);
	engine_write(fil,&wall[0],sizeof(walltype)*board_count(numwalls));


 numsprites=0;j=0;
count_status:
 i=headspritestat[j];
count_link:
 if(i==-1) goto next_count_status;
 ++numsprites;i=nextspritestat[i];goto count_link;
next_count_status:
 ++j;if(j<MAXSTATUS) goto count_status;
 engine_write(fil,&numsprites,2);
 j=0;
write_status:
 i=headspritestat[j];
write_link:
 if(i==-1) goto next_write_status;
 engine_write(fil,((char *)sprite+board_sprite_bytes(i)),sizeof(spritetype));
 i=nextspritestat[i];goto write_link;
next_write_status:
 ++j;if(j<MAXSTATUS) goto write_status;
 engine_close(fil);return 0;
}

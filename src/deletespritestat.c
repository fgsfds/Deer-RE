/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
/* Preserve the original wide loads and their relocation bases. The signed
 * short occupies the high half of the loaded DWORD; stores remain 16-bit. */
#define list_read_short(a,i) ((*(volatile long *)((char *)&(a)[i]-2))>>16)
#define sprite_field(i,f) ((*(volatile long *)((char *)&sprite[i].f-2))>>16)
#define MAXSECTORS 1024
#define MAXSTATUS 1024
#define MAXSPRITES 4096
#pragma pack(push,1)
typedef struct {
 long x,y,z;short cstat,picnum;signed char shade;
 char pal,clipdist,filler;unsigned char xrepeat,yrepeat;
 signed char xoffset,yoffset;short sectnum,statnum;
 short ang,owner,xvel,yvel,zvel,lotag,hitag,extra;
} spritetype;
#pragma pack(pop)
typedef char sprite_size_is_44[(sizeof(spritetype)==44)?1:-1];
extern spritetype sprite[];
extern short headspritesect[],headspritestat[],prevspritesect[],prevspritestat[],nextspritesect[],nextspritestat[];
long insertspritestat(short);
#pragma aux insertspritestat modify exact [eax]
long insertspritesect(short);
#pragma aux insertspritesect modify exact [eax]
long deletespritestat(short);
#pragma aux deletespritestat modify exact [eax]
long deletespritesect(short);
#pragma aux deletespritesect modify exact [eax]
long deletespritestat (short deleteme);
#pragma aux deletespritestat modify exact [eax]
long deletespritestat (short deleteme)
{
 long listnum;
	if (sprite[deleteme].statnum == MAXSTATUS)
		goto invalid_sprite;

	listnum=sprite_field(deleteme,statnum);
 if(list_read_short(headspritestat,listnum)==deleteme) goto unlink_head;
unlink_neighbors:

	if (prevspritestat[deleteme] >= 0) nextspritestat[list_read_short(prevspritestat,deleteme)] = nextspritestat[deleteme];
	if (nextspritestat[deleteme] >= 0) prevspritestat[list_read_short(nextspritestat,deleteme)] = prevspritestat[deleteme];

	if (headspritestat[MAXSTATUS] >= 0) prevspritestat[list_read_short(headspritestat,MAXSTATUS)] = deleteme;
	prevspritestat[deleteme] = -1;
	nextspritestat[deleteme] = headspritestat[MAXSTATUS];
	headspritestat[MAXSTATUS] = deleteme;

	sprite[deleteme].statnum = MAXSTATUS;
	return(0);
invalid_sprite: return -1;
unlink_head:
 headspritestat[listnum]=nextspritestat[deleteme];
 goto unlink_neighbors;
}

/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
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
long insertsprite(short sectnum, short statnum);
#pragma aux insertsprite modify exact [eax]
long insertsprite(short sectnum, short statnum)
{
	insertspritestat(statnum);
	return(insertspritesect(sectnum));
}

/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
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
/* These aliases are exactly two bytes before each array. Only indices
 * 1 through the array length are used, retaining the original fixup bases. */
extern short headspritesect_before[],headspritestat_before[],nextspritesect_before[],nextspritestat_before[];
void initspritelists(void);
#pragma aux initspritelists modify exact [eax]
/* Field views start at sprite +24 and +26 and retain the 44-byte stride. */
typedef struct {short value;char rest[42];} sprite_field_view;
typedef char field_view_size_is_44[(sizeof(sprite_field_view)==44)?1:-1];
extern sprite_field_view sprite_sector_fields[],sprite_status_fields[];
void initspritelists(void) {
 long i;long old_index;volatile short *previous;
 i=0;do {++i;headspritesect_before[i]=-1;}while(i<MAXSECTORS);
 headspritesect[MAXSECTORS]=0;
 for(i=0;i<MAXSPRITES;) {
  old_index=i;previous=&prevspritesect[i];*previous=i-1;
  ++i;nextspritesect_before[i]=i;sprite_sector_fields[old_index].value=MAXSECTORS;
 }
 prevspritesect[0]=-1;nextspritesect[MAXSPRITES-1]=-1;
 i=0;do {++i;headspritestat_before[i]=-1;}while(i<MAXSTATUS);
 headspritestat[MAXSTATUS]=0;
 for(i=0;i<MAXSPRITES;) {
  old_index=i;previous=&prevspritestat[i];*previous=i-1;
  ++i;nextspritestat_before[i]=i;sprite_status_fields[old_index].value=MAXSTATUS;
 }
 prevspritestat[0]=-1;nextspritestat[MAXSPRITES-1]=-1;
}

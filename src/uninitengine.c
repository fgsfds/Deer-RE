/* Adapted from Ken Silverman's ENGINE.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
typedef char engine_helper_long_is_32[(sizeof(long)==4)?1:-1];
#define NULL ((void *)0)
#define MAXPALOOKUPS 256
extern char vidoption,screenalloctype;
extern long artfil;
extern volatile long stereomode;
extern char *transluc,*pic,*screen,*palookup[];
void engine_free(void *);
#pragma aux engine_free modify exact [eax]
void kclose(long);
#pragma aux kclose modify exact [eax]
void uninitvesa(void);
#pragma aux uninitvesa modify exact [eax]
void setstereo(long);
#pragma aux setstereo modify exact [eax]
void uninitengine(void);
#pragma aux uninitengine modify exact [eax]
void uninitengine(void) {
 long i;
 if(vidoption==1) goto video;
after_video:
 if(artfil!=-1) kclose(artfil);
 if(stereomode) setstereo(0);
 if(transluc!=NULL) {engine_free(transluc);transluc=NULL;}
 if(pic!=NULL) {engine_free(pic);pic=NULL;}
 if(screen!=NULL) goto clear_screen;
clear_palette:
 for(i=0;i<256;i++) if(palookup[i]!=NULL) {engine_free(palookup[i]);palookup[i]=NULL;}
 return;
video:
 uninitvesa();goto after_video;
clear_screen:
 if(screenalloctype==0) engine_free(screen);
 screen=NULL;goto clear_palette;
}

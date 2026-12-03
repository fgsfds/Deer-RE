/* Adapted from Ken Silverman's CACHE1D.C (1993-1997), as distributed in
 * NBlood/Redneck-Rampage-RE revision 4109fb04260eaaddf9ccfcd5ef42bcd355b5f353.
 * See BUILDLIC.TXT and docs/EXACT-BUILD.md for source and license provenance. */
/* The three entries share the original unlock/return tail.
 * Keep the writer's five allocations on lock[0], as in the pinned code. */
#define LZWSIZE 16384
typedef char cache_transfer_long_is_32[(sizeof(long)==4)?1:-1];
typedef char cache_transfer_short_is_16[(sizeof(short)==2)?1:-1];
#define NULL ((void *)0)
typedef unsigned long size_t;
typedef void FILE;
extern char *lzwbuf1,*lzwbuf4,*lzwbuf5,lzwbuflock[];
extern short *lzwbuf2,*lzwbuf3;
void allocache(long *,long,char *);
#pragma aux allocache modify exact [eax ebx edx]
long compress(char *,long,char *);
#pragma aux compress modify exact [eax ebx edx]
long uncompress(char *,long,char *);
#pragma aux uncompress modify exact [eax ebx edx]
long kread(long,void *,long);
#pragma aux kread modify exact [eax ebx edx]
size_t fread(void *,size_t,size_t,FILE *);
#pragma aux fread modify exact [eax ebx ecx edx]
size_t fwrite(const void *,size_t,size_t,FILE *);
#pragma aux fwrite modify exact [eax ebx ecx edx]
void kdfread(void *,size_t,size_t,long);
#pragma aux kdfread modify exact [eax ebx ecx edx]
void dfread(void *,size_t,size_t,FILE *);
#pragma aux dfread modify exact [eax ebx ecx edx]
void dfwrite(void *,size_t,size_t,FILE *);
#pragma aux dfwrite modify exact [eax ebx ecx edx]
void kdfread(void *buffer,size_t dasizeof,size_t count,long fil) {
 long i,j,k,kgoal;short leng;char *ptr;
 lzwbuflock[0]=lzwbuflock[1]=lzwbuflock[2]=lzwbuflock[3]=lzwbuflock[4]=200;
 if(lzwbuf1==NULL) goto allocate_first;
after_first:
 if(lzwbuf2==NULL) allocache((long *)&lzwbuf2,34816,&lzwbuflock[1]);
 if(lzwbuf3==NULL) allocache((long *)&lzwbuf3,34816,&lzwbuflock[2]);
 if(lzwbuf4==NULL) allocache((long *)&lzwbuf4,16384,&lzwbuflock[3]);
 if(lzwbuf5==NULL) allocache((long *)&lzwbuf5,17408,&lzwbuflock[4]);
 if(dasizeof>16384) goto normalize;
read_initial:
 ptr=buffer;kread(fil,&leng,2);kread(fil,lzwbuf5,(long)leng);
 k=0;kgoal=uncompress(lzwbuf5,(long)leng,lzwbuf4);
 for(j=0;j<dasizeof;j++) ptr[j]=lzwbuf4[j];
 k+=dasizeof;i=1;
record_test:
 if(i>=count) goto finish;
 if(k>=kgoal) goto next_block;
delta_start:
 j=0;
delta_test:
 if(j>=dasizeof) goto advance;
 ptr[j+dasizeof]=(ptr[j]+lzwbuf4[j+k])&255;++j;goto delta_test;
allocate_first:
 allocache((long *)&lzwbuf1,17408,&lzwbuflock[0]);goto after_first;
normalize:
 count*=dasizeof;dasizeof=1;goto read_initial;
next_block:
 kread(fil,&leng,2);kread(fil,lzwbuf5,(long)leng);
 k=0;kgoal=uncompress(lzwbuf5,(long)leng,lzwbuf4);goto delta_start;
advance:
 k+=dasizeof;ptr+=dasizeof;++i;goto record_test;
finish:
 lzwbuflock[0]=lzwbuflock[1]=lzwbuflock[2]=lzwbuflock[3]=lzwbuflock[4]=1;
}

void dfread(void *buffer,size_t dasizeof,size_t count,FILE * fil) {
 long i,j,k,kgoal;short leng;char *ptr;
 lzwbuflock[0]=lzwbuflock[1]=lzwbuflock[2]=lzwbuflock[3]=lzwbuflock[4]=200;
 if(lzwbuf1==NULL) goto allocate_first;
after_first:
 if(lzwbuf2==NULL) allocache((long *)&lzwbuf2,34816,&lzwbuflock[1]);
 if(lzwbuf3==NULL) allocache((long *)&lzwbuf3,34816,&lzwbuflock[2]);
 if(lzwbuf4==NULL) allocache((long *)&lzwbuf4,16384,&lzwbuflock[3]);
 if(lzwbuf5==NULL) allocache((long *)&lzwbuf5,17408,&lzwbuflock[4]);
 if(dasizeof>16384) goto normalize;
read_initial:
 ptr=buffer;fread(&leng,2,1,fil);fread(lzwbuf5,(long)leng,1,fil);
 k=0;kgoal=uncompress(lzwbuf5,(long)leng,lzwbuf4);
 for(j=0;j<dasizeof;j++) ptr[j]=lzwbuf4[j];
 k+=dasizeof;i=1;
record_test:
 if(i>=count) goto finish;
 if(k>=kgoal) goto next_block;
delta_start:
 j=0;
delta_test:
 if(j>=dasizeof) goto advance;
 ptr[j+dasizeof]=(ptr[j]+lzwbuf4[j+k])&255;++j;goto delta_test;
allocate_first:
 allocache((long *)&lzwbuf1,17408,&lzwbuflock[0]);goto after_first;
normalize:
 count*=dasizeof;dasizeof=1;goto read_initial;
next_block:
 fread(&leng,2,1,fil);fread(lzwbuf5,(long)leng,1,fil);
 k=0;kgoal=uncompress(lzwbuf5,(long)leng,lzwbuf4);goto delta_start;
advance:
 k+=dasizeof;ptr+=dasizeof;++i;goto record_test;
finish:
 lzwbuflock[0]=lzwbuflock[1]=lzwbuflock[2]=lzwbuflock[3]=lzwbuflock[4]=1;
}
void dfwrite(void *buffer,size_t dasizeof,size_t count,FILE *fil) {
 long i,j,k;short leng;char *ptr;
 lzwbuflock[0]=lzwbuflock[1]=lzwbuflock[2]=lzwbuflock[3]=lzwbuflock[4]=200;
 if(lzwbuf1==NULL) goto allocate_first;
after_first:
 if(lzwbuf2==NULL) allocache((long *)&lzwbuf2,34816,&lzwbuflock[0]);
 if(lzwbuf3==NULL) allocache((long *)&lzwbuf3,34816,&lzwbuflock[0]);
 if(lzwbuf4==NULL) allocache((long *)&lzwbuf4,16384,&lzwbuflock[0]);
 if(lzwbuf5==NULL) allocache((long *)&lzwbuf5,17408,&lzwbuflock[0]);
 if(dasizeof>16384) {count*=dasizeof;dasizeof=1;}
 ptr=buffer;
 for(j=0;j<dasizeof;j++) lzwbuf4[j]=ptr[j];
 k=dasizeof;if(k>16384-dasizeof) goto initial_flush;
record_start:
 i=1;
record_test:
 if(i>=count) goto last_block;
 j=0;
delta_test:
 if(j>=dasizeof) goto check_flush;
 lzwbuf4[j+k]=(ptr[j+dasizeof]-ptr[j])&255;++j;goto delta_test;
allocate_first:
 allocache((long *)&lzwbuf1,17408,&lzwbuflock[0]);goto after_first;
initial_flush:
 leng=(short)compress(lzwbuf4,k,lzwbuf5);k=0;
 fwrite(&leng,2,1,fil);fwrite(lzwbuf5,(long)leng,1,fil);goto record_start;
check_flush:
 k+=dasizeof;if(k>16384-dasizeof) goto block_flush;
advance:
 ptr+=dasizeof;++i;goto record_test;
block_flush:
 leng=(short)compress(lzwbuf4,k,lzwbuf5);k=0;
 fwrite(&leng,2,1,fil);fwrite(lzwbuf5,(long)leng,1,fil);goto advance;
last_block:
 if(k<=0) goto finish;
 leng=(short)compress(lzwbuf4,k,lzwbuf5);
 fwrite(&leng,2,1,fil);fwrite(lzwbuf5,(long)leng,1,fil);
finish:
 lzwbuflock[0]=lzwbuflock[1]=lzwbuflock[2]=lzwbuflock[3]=lzwbuflock[4]=1;
}

/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct sector {
 short wallptr,wallnum;int ceilingz,floorz;short ceilingstat,floorstat;
 short ceilingpicnum,ceilingheinum;signed char ceilingshade;unsigned char ceilingpal,ceilingxpanning,ceilingypanning;
 short floorpicnum,floorheinum;signed char floorshade;unsigned char floorpal,floorxpanning,floorypanning;
 char visibility,filler;short lotag,hitag,extra;
};
extern const char error_text[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void game_exit(const char *);
#pragma aux game_exit modify exact [eax]
void trace_sector(struct sector *,const char *);
#pragma aux trace_sector modify exact [eax]
void trace_sector(struct sector * index,const char *text) {
    if(!index) {
        print_notice(text);
        game_exit(error_text);
    }
}

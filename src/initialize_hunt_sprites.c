/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct sprite {int x,y,z;short cstat,picnum;signed char shade;unsigned char pal,clipdist,filler;unsigned char xrepeat,yrepeat;signed char xoffset,yoffset;short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra;};
struct sector {short wallptr,wallnum;int ceilingz,floorz;short ceilingstat,floorstat;short ceilingpicnum,ceilingheinum;signed char ceilingshade;unsigned char ceilingpal,ceilingxpanning,ceilingypanning;short floorpicnum,floorheinum;signed char floorshade;unsigned char floorpal,floorxpanning,floorypanning;char visibility,filler;short lotag,hitag,extra;};
struct wall {int x,y;short point2,nextwall,nextsector,cstat;char tail[16];};
extern struct sprite sprites[4096];
extern struct sector sectors[1024];
extern struct wall walls[8192];
extern short numsectors,numwalls,tile_width[9216],tile_height[9216];
extern int tile_memory[9216],level;
extern const char text0[],text1[],text2[],text3[],text4[],text5[],text6[],text7[],text8[],text9[],text10[],text11[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void print_notice_pair(const char *,int);
#pragma aux print_notice_pair modify exact [eax]
void delete_sprite(int);
#pragma aux delete_sprite modify exact [eax]
int is_blocking_sprite(short);
#pragma aux is_blocking_sprite modify exact [eax]
void limit_sprite_count(short,unsigned);
#pragma aux limit_sprite_count modify exact [eax edx]
char random_percent_byte(int,int);
#pragma aux random_percent_byte modify exact [eax edx]
int change_sprite_stat(short,int);
#pragma aux change_sprite_stat modify exact [eax edx]
int game_random(void);
#pragma aux game_random modify exact [eax]
void configure_hunt_level(int);
#pragma aux configure_hunt_level modify exact [eax]
int hunt_abs(int);
#pragma aux hunt_abs = "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [eax] value [eax] modify exact [eax];
int tile_scale7(int,int);
#pragma aux tile_scale7 = "imul edx" "shrd eax,edx,7" parm nomemory [eax] [edx] value [eax] modify exact [eax edx];
void setup_59c20(void);
#pragma aux setup_59c20 modify exact [eax]
void setup_54a2c(void);
#pragma aux setup_54a2c modify exact [eax]
void setup_55f8c(void);
#pragma aux setup_55f8c modify exact [eax]
void setup_566f0(void);
#pragma aux setup_566f0 modify exact [eax]
void setup_558f4(void);
#pragma aux setup_558f4 modify exact [eax]
void setup_56ab8(void);
#pragma aux setup_56ab8 modify exact [eax]
void setup_573c0(void);
#pragma aux setup_573c0 modify exact [eax]
void setup_59314(void);
#pragma aux setup_59314 modify exact [eax]
void setup_55184(void);
#pragma aux setup_55184 modify exact [eax]
void setup_57b24(void);
#pragma aux setup_57b24 modify exact [eax]
void setup_58388(void);
#pragma aux setup_58388 modify exact [eax]
void setup_59b50(void);
#pragma aux setup_59b50 modify exact [eax]
void setup_299c0(void);
#pragma aux setup_299c0 modify exact [eax]
void setup_level(int);
#pragma aux setup_level modify exact [eax]
int classifier_dx(int);
#pragma aux classifier_dx = parm nomemory [edx] value [edx] modify exact [];
short width_dx(short);
#pragma aux width_dx = parm nomemory [dx] value [dx] modify exact [];
short width_ax(short);
#pragma aux width_ax = parm nomemory [ax] value [ax] modify exact [];
short zero_dx(short);
#pragma aux zero_dx = parm nomemory [dx] value [dx] modify exact [];
unsigned char repeat_al(unsigned char);
#pragma aux repeat_al = parm nomemory [al] value [al] modify exact [];
int classifier_ax(int);
#pragma aux classifier_ax = parm nomemory [eax] value [eax] modify exact [];
short reset_dx(short);
#pragma aux reset_dx = parm nomemory [dx] value [dx] modify exact [edx];
short pic_ax(short);
#pragma aux pic_ax = parm nomemory [ax] value [ax] modify exact [];
short cstat_dx(short);
#pragma aux cstat_dx = parm nomemory [dx] value [dx] modify exact [edx];
int sum_dx(int);
#pragma aux sum_dx = parm nomemory [edx] value [edx] modify exact [];
int loaded_cx(int);
#pragma aux loaded_cx = parm nomemory [ecx] value [ecx] modify exact [];
int width_si(int);
#pragma aux width_si = parm nomemory [esi] value [esi] modify exact [];
int height_si(int);
#pragma aux height_si = parm nomemory [esi] value [esi] modify exact [];
int width_di(int);
#pragma aux width_di = parm nomemory [edi] value [edi] modify exact [];
int tile_pic_ax(int);
#pragma aux tile_pic_ax = parm nomemory [eax] value [eax] modify exact [];
unsigned char repeat_dl(unsigned char);
#pragma aux repeat_dl = parm nomemory [dl] value [dl] modify exact [];
/* Zero-byte ABI identities retain the original register lifetimes. Twelve
 * guarded register/order adjustments preserve the original encodings. The
 * absolute value and four signed multiply/shift kernels remain inline. */
void initialize_hunt_sprites(void) {
    int i,count=0,nonanimal,prop,total,loaded;
    short sect,ci,pic;
    volatile unsigned char repeat;
    volatile int width;
    print_notice(text0);
    print_notice_pair(text1,level);
    setup_59c20();
    setup_54a2c();
    for(i=0;i<4096;i++) {
        sprites[i].cstat=zero_dx(0);
        sprites[i].pal=0;
        sect=sprites[i].sectnum;
        sprites[i].statnum=zero_dx(0);
        ci=(short)i;
        if(ci<0 || ci>=4096) nonanimal=0;
        else switch((unsigned short)sprites[ci].picnum) {
            case 0x1351:
            case 0x1603:
            case 0x1a02:
            case 0x434:
            case 0x10a4:
            nonanimal=0;
            break;
            default:
            nonanimal=1;
        }
        if(classifier_dx(nonanimal) && sect>=0 && sect<numsectors && !sectors[sect].ceilingheinum && !sectors[sect].floorheinum && hunt_abs(sprites[i].z-sectors[sect].floorz)>1024 && sprites[i].z<sectors[sect].floorz) {
            print_notice_pair(text2,i);
            print_notice_pair(text3,sprites[i].x);
            print_notice_pair(text4,sprites[i].y);
            print_notice_pair(text5,sprites[i].z);
            print_notice_pair(text6,sect);
             {
                short reset=reset_dx(0);
                delete_sprite(i);
                sprites[i].picnum=reset;
                sprites[i].cstat=reset;
            }
        }
        if(i<0 || i>=4096) prop=0;
        else switch((unsigned short)sprites[i].picnum) {
            case 0xa2b:
            case 0xbae:
            case 0x3d0:
            case 0x3d1:
            prop=1;
            break;
            default:
            prop=0;
        }
        if(classifier_ax(prop)) {
            sprites[i].cstat=1;
            sprites[i].clipdist=8;
        }
        if(is_blocking_sprite((short)i)) {
            sprites[i].cstat=1;
            sprites[i].xoffset=0;
            sprites[i].yoffset=0;
            sprites[i].clipdist=8;
        }
        pic=pic_ax(sprites[i].picnum);
        if(pic==998 || pic==999 || pic==1007 || pic==1008) {
            *(volatile short *)&sprites[i].cstat=32;
            *(volatile unsigned char *)&sprites[i].clipdist=127;
        }
        if(sprites[i].picnum) count++;
    }
    limit_sprite_count(0x1351,4);
    limit_sprite_count(0x1603,4);
    limit_sprite_count(0x10a4,8);
    limit_sprite_count(0x1a02,4);
    limit_sprite_count(0x1b99,64);
    for(i=0;i<4096;i++) {
        if(sprites[i].picnum==4945) {
            sprites[i].cstat=cstat_dx(257);
            change_sprite_stat((short)i,1);
            sprites[i].xrepeat=10+random_percent_byte(5,125);
            sprites[i].yrepeat=10+random_percent_byte(5,125);
            sprites[i].clipdist=tile_scale7(repeat_al(sprites[i].xrepeat),width_dx(tile_width[tile_pic_ax(sprites[i].picnum)]));
        }
        if(sprites[i].picnum==5635) {
            sprites[i].cstat=cstat_dx(257);
            change_sprite_stat((short)i,1);
            sprites[i].xrepeat=14+random_percent_byte(7,100);
            sprites[i].yrepeat=14+random_percent_byte(7,100);
             {
                repeat=repeat_dl(sprites[i].xrepeat);
                sprites[i].clipdist=tile_scale7(repeat,width_ax(tile_width[tile_pic_ax(sprites[i].picnum)]));
            }
        }
        if(sprites[i].picnum==4260) {
            sprites[i].cstat=cstat_dx(257);
            change_sprite_stat((short)i,1);
            sprites[i].xrepeat=8+random_percent_byte(4,100);
            sprites[i].yrepeat=8+random_percent_byte(4,100);
            sprites[i].clipdist=tile_scale7(repeat_al(sprites[i].xrepeat),width_dx(tile_width[tile_pic_ax(sprites[i].picnum)]));
        }
        if(sprites[i].picnum==6658) {
            sprites[i].cstat=cstat_dx(257);
            change_sprite_stat((short)i,1);
            sprites[i].xrepeat=8+random_percent_byte(4,100);
            sprites[i].yrepeat=8+random_percent_byte(4,100);
             {
                repeat=repeat_dl(sprites[i].xrepeat);
                sprites[i].clipdist=tile_scale7(repeat,width_ax(tile_width[tile_pic_ax(sprites[i].picnum)]));
            }
        }
        if(sprites[i].picnum==0x1b99) {
            sprites[i].cstat=0;
            sprites[i].z-=game_random()<<3;
            change_sprite_stat((short)i,801);
        }
    }
    print_notice_pair(text7,numsectors);
    print_notice_pair(text8,numwalls);
    print_notice_pair(text9,count);
    for(i=0;i<numwalls;i++) if(walls[i].nextsector!=-1) *((unsigned char *)&walls[i].cstat)&=0xbf;
    total=0;
    loaded=0;
    for(i=0;i<9216;i++) if(tile_memory[i]) {
        width=width_si(tile_width[i]);
        total=sum_dx(total)+height_si(tile_height[i])*width_di(width);
        loaded=loaded_cx(loaded)+1;
    }
    print_notice_pair(text10,total);
    print_notice_pair(text11,loaded);
    setup_55f8c();
    setup_566f0();
    setup_558f4();
    setup_56ab8();
    setup_573c0();
    setup_59314();
    configure_hunt_level(level);
    setup_55184();
    setup_57b24();
    setup_58388();
    setup_59b50();
    setup_level(level);
    setup_299c0();
}

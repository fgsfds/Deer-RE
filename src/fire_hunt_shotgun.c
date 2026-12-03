/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct player_record {
 char prefix[0x214];long posx,posy,posz,horiz;char gap224[0x20];long pyoff;
 char gap248[0x4c];short ang,oang,angvel,cursectnum;char gap29c[0x5c];short i;
 char gap2fa[0x319];long moving,running;char tail[8];
};
struct sprite_record { long x,y,z;short cstat,picnum;char shade;unsigned char pal,clipdist,filler,xrepeat,yrepeat;char xoffset,yoffset;short sectnum;char tail[18]; };
struct sector_record {short wallptr,wallnum;long ceilingz,floorz;short ceilingstat,floorstat;char middle[18];short lotag,hitag,extra;};
struct water_record {short sprite;unsigned char xrepeat;};
struct weapon_frame {unsigned duration;long tile,x,y,next;};
extern struct player_record players[16];
extern struct sprite_record sprites[4096];
extern struct sector_record sectors[1024];
extern struct water_record water_sprites[4096];
extern unsigned char water_wave[6];
extern long water_count,water_phase;
extern int shotgun_state,shotgun_loaded,shotgun_ammo,shotgun_first;
extern int rifle_state,rifle_loaded,rifle_ammo,rifle_first;
extern unsigned shotgun_clock,rifle_clock,shotgun_bob_clock,rifle_bob_clock;
extern int shotgun_bob,rifle_bob,shotgun_bob_x[8],shotgun_bob_y[8],rifle_bob_x[8],rifle_bob_y[8];
extern struct weapon_frame shotgun_frames[15],rifle_frames[17],rifle_view_frames[17];
extern long rifle_saved_ceiling[1024];
extern short myconnectindex,numplayers,numsectors,sintable[2048];
extern volatile unsigned totalclock;
extern long view_x1,view_y1,view_x2,view_y2;
extern const char water_sprite_error[],water_phase_error[],shotgun_state_player[],rifle_state_player[],shotgun_render_state_error[],shotgun_render_player_error[],shotgun_bob_error[],rifle_render_state_error[],rifle_render_player_error[],rifle_bob_error[],rifle_fire_player[],rifle_fire_pointer[],rifle_hitsect_error[],rifle_hitsprite_label[],rifle_cstat_error[],rifle_hitsector_label[],rifle_rest_error[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void check_player(short,const char *);
#pragma aux check_player modify exact [eax]
void check_player_pointer(struct player_record *,const char *);
#pragma aux check_player_pointer modify exact [eax]
void check_sprite(long,const char *);
#pragma aux check_sprite modify exact [eax]
void check_sector(long,const char *);
#pragma aux check_sector modify exact [eax]
void player_sound(long,long);
#pragma aux player_sound modify exact [eax]
void hunt_quote(long);
#pragma aux hunt_quote modify exact [eax]
void weapon_notice(long);
#pragma aux weapon_notice modify exact [eax]
int set_shotgun_state(int);
#pragma aux set_shotgun_state modify exact [eax]
int set_rifle_state(int);
#pragma aux set_rifle_state modify exact [eax]
void reload_shotgun(void);
#pragma aux reload_shotgun modify exact [eax]
void reload_rifle(void);
#pragma aux reload_rifle modify exact [eax]
void initialize_scope_sprites(void);
#pragma aux initialize_scope_sprites modify exact [eax]
int hunt_tick(int);
#pragma aux hunt_tick modify exact [eax]
void draw_scope_reticle(void);
#pragma aux draw_scope_reticle modify exact [eax]
void draw_hunt_scope(int,int);
#pragma aux draw_hunt_scope modify exact [eax edx]
void rotate_sprite(long,long,long,long,long,long,long,long,long,long,long,long);
#pragma aux rotate_sprite modify exact [eax ebx ecx edx]
void hitscan(long,long,long,long,long,long,long,short *,short *,short *,long *,long *,long *,unsigned);
#pragma aux hitscan modify exact [eax ebx ecx edx]
void report_impact(long,long,long,long,long,long);
#pragma aux report_impact modify exact [eax ebx ecx edx]
void record_trophy_hit(long,long);
#pragma aux record_trophy_hit modify exact [eax]
void damage_hunt_sprite(long);
#pragma aux damage_hunt_sprite modify exact [eax]
typedef char player_stride_check[sizeof(struct player_record)==0x623?1:-1];
typedef char sprite_stride_check[sizeof(struct sprite_record)==44?1:-1];
typedef char sector_stride_check[sizeof(struct sector_record)==40?1:-1];
typedef char water_stride_check[sizeof(struct water_record)==3?1:-1];
typedef char weapon_stride_check[sizeof(struct weapon_frame)==20?1:-1];

extern long shotgun_saved_ceiling[1024];
extern const char shotgun_fire_player[],shotgun_fire_pointer[],shotgun_hitsect_error[],shotgun_hitsprite_label[],shotgun_cstat_error[],shotgun_hitsector_label[],shotgun_rest_error[];
void fire_hunt_shotgun(short player) {
 short hitsect=0,hitwall=0,hitsprite=0,angle;
 long hitx=0,hity=0,hitz=0,fromx,fromy,fromz,dx,dy,dz;
 int pellets,hsmall,hlarge,vsmall,vlarge,i;
 struct player_record *ps;
 if(!shotgun_loaded && shotgun_state==5) hunt_quote(16);
 if(shotgun_state==5 && shotgun_loaded && set_shotgun_state(6)==6) {
  check_player(player,shotgun_fire_player);
  ps=&players[player];pellets=9;check_player_pointer(ps,shotgun_fire_pointer);
  player_sound(4,ps->i);
  do {
   fromx=ps->posx;fromy=ps->posy;fromz=ps->posz+ps->pyoff;
   if(shotgun_ammo==7) {angle=2;hsmall=4;hlarge=8;vsmall=2048;vlarge=4096;}
   else {angle=2;hsmall=2;hlarge=4;vsmall=512;vlarge=1024;}
   dz=(100-ps->horiz)<<11;
   switch(pellets) {
   case 9:
    angle+=ps->ang;angle=(angle-hsmall)&2047;
    dx=sintable[(angle+512)&2047];dy=sintable[angle&2047];
    dz=dz+vsmall;
    break;
   case 8:
    angle+=ps->ang;angle=(angle+hsmall)&2047;
    dx=sintable[(angle+512)&2047];dy=sintable[angle&2047];
    dz=dz+vsmall;
    break;
   case 7:
    angle+=ps->ang;angle=(angle-hsmall)&2047;
    dx=sintable[(angle+512)&2047];dy=sintable[angle&2047];
    dz=dz-vsmall;
    break;
   case 6:
    angle+=ps->ang;angle=(angle+hsmall)&2047;
    dx=sintable[(angle+512)&2047];dy=sintable[angle&2047];
    dz=dz-vsmall;
    break;
   case 5:
    angle+=ps->ang;angle=(angle)&2047;
    dx=sintable[(angle+512)&2047];dy=sintable[angle&2047];
    dz=dz-vlarge;
    break;
   case 4:
    angle+=ps->ang;angle=(angle)&2047;
    dx=sintable[(angle+512)&2047];dy=sintable[angle&2047];
    dz=dz+vlarge;
    break;
   case 3:
    angle+=ps->ang;angle=(angle-hlarge)&2047;
    dx=sintable[(angle+512)&2047];dy=sintable[angle&2047];
    break;
   case 2:
    angle+=ps->ang;angle=(angle+hlarge)&2047;
    dx=sintable[(angle+512)&2047];dy=sintable[angle&2047];
    break;
   case 1:
    angle+=ps->ang;angle=(angle)&2047;
    dx=sintable[(angle+512)&2047];dy=sintable[angle&2047];
    break;
   default:return;
   }
   for(i=0;i<numsectors;i++) {shotgun_saved_ceiling[i]=sectors[i].ceilingz;sectors[i].ceilingz=-409600;}
   hitscan(fromx,fromy,fromz,ps->cursectnum,dx,dy,dz,&hitsect,&hitwall,&hitsprite,&hitx,&hity,&hitz,0x1000040);
   for(i=0;i<numsectors;i++) sectors[i].ceilingz=shotgun_saved_ceiling[i];
   --pellets;
   if(hitsect<0) {print_notice(shotgun_hitsect_error);return;}
   report_impact(hitwall,hitsprite,hitsect,hitx,hity,hitz);
   if(hitsprite>=0) {
    check_sprite(hitsprite,shotgun_hitsprite_label);
    if(sprites[hitsprite].cstat==32768) {print_notice(shotgun_cstat_error);return;}
    check_sector(sprites[hitsprite].sectnum,shotgun_hitsector_label);
    if(sectors[sprites[hitsprite].sectnum].hitag==2000) {print_notice(shotgun_rest_error);return;}
    record_trophy_hit(hitsprite,shotgun_ammo);damage_hunt_sprite(hitsprite);
    if(pellets>0) continue;
    return;
   }
   hunt_quote(4);
  } while(pellets>0);
 }
}

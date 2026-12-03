/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct player_record {
 char prefix[0x214];long posx,posy,posz,horiz;char gap224[0x20];long pyoff;
 char gap248[0x4c];short ang,oang,angvel,cursectnum;char gap29c[0x5c];short i;
 char gap2fa[0x319];long moving,running;char tail[4];long range_weapon;
};
struct sprite_record { long x,y,z;short cstat,picnum;char shade;unsigned char pal,clipdist,filler,xrepeat,yrepeat;char xoffset,yoffset;short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra; };
struct sector_record {short wallptr,wallnum;long ceilingz,floorz;short ceilingstat,floorstat,ceilingpicnum,ceilingheinum;char ceilingshade;unsigned char ceilingpal,ceilingxpanning,ceilingypanning;short floorpicnum,floorheinum;char floorshade;unsigned char floorpal,floorxpanning,floorypanning,visibility,filler;short lotag,hitag,extra;};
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

extern short screenpeek,headspritestat[1025],nextspritestat[4096];
extern int level_number,deer_track_count,deer_track_limit,boar_track_count,boar_track_limit;
extern const char snow_player_label[],snow_sector_error[],snow_change_error[],deer_oldest_label[],deer_insert_error[],deer_limit_label[],deer_invalid_track[],deer_track_pointer[],boar_oldest_label[],boar_insert_error[],boar_limit_label[],boar_invalid_track[],boar_track_pointer[];
int hunt_random(void);
#pragma aux hunt_random modify exact [eax]
int inside(long,long,long);
#pragma aux inside modify exact [eax]
int change_sprite_sector(long,long);
#pragma aux change_sprite_sector modify exact [eax edx]
short insert_sprite(long,long);
#pragma aux insert_sprite modify exact [eax ebx edx]
int set_sprite(long,long,long,long);
#pragma aux set_sprite modify exact [eax ebx ecx edx]
int change_sprite_status(long,long);
#pragma aux change_sprite_status modify exact [eax edx]
void check_sprite_pointer(volatile struct sprite_record *,const char *);
#pragma aux check_sprite_pointer modify exact [eax]
void get_z_range(long,long,long,long,long *,long *,long *,long *,long,unsigned);
#pragma aux get_z_range modify exact [eax ebx ecx edx]
void log_number(const char *,long);
#pragma aux log_number modify exact [eax]
short oldest_deer_track(void);
#pragma aux oldest_deer_track modify exact [eax]
short oldest_boar_track(void);
#pragma aux oldest_boar_track modify exact [eax]
void move_hunt_snow(void);
#pragma aux move_hunt_snow modify exact [eax]

extern int deer_drop_count,boar_drop_count;
extern short wind_angle;
extern unsigned hunt_ticks,hunt_subsecond,hunt_seconds,hunt_minutes,timer0,timer1,timer2,timer3;
extern unsigned range_minutes,range_seconds,range_tick_clock,range_end_clock;
extern volatile unsigned range_hits;
extern int range_state,map_enabled;
extern unsigned char map_sectors[128],map_walls[1024];
extern long screen_width,screen_height;
extern const char track_capacity_error[],upwind_sprite_label[],upwind_pointer_label[],upwind_player_label[],upwind_player_pointer_label[],tracks_sprite_label[],tracks_pointer_label[],tracks_sector_label[],tracks_sector_pointer_label[],drops_sprite_label[],drops_pointer_label[],drops_sector_label[],drops_sector_pointer_label[],deer_drop_error[],deer_drop_pointer[],boar_drop_error[],boar_drop_pointer[],range_player_label[],target_sprite_label[];
short get_angle(long,long);
#pragma aux get_angle modify exact [eax edx]
void check_sector_pointer(struct sector_record *,const char *);
#pragma aux check_sector_pointer modify exact [eax]
void leave_deer_track(short);
#pragma aux leave_deer_track modify exact [eax]
void leave_boar_track(short);
#pragma aux leave_boar_track modify exact [eax]
void leave_deer_droppings(short);
#pragma aux leave_deer_droppings modify exact [eax]
void leave_boar_droppings(short);
#pragma aux leave_boar_droppings modify exact [eax]
short insert_drop_sprite(long);
#pragma aux insert_drop_sprite modify exact [eax ebx edx]
void check_high_score(void);
#pragma aux check_high_score modify exact [eax]
void show_quote(long,struct player_record *);
#pragma aux show_quote modify exact [eax edx]
int random_target_speed(void);
#pragma aux random_target_speed modify exact [eax]

struct wall_record {long x,y;short point2,nextwall,nextsector,cstat,picnum,overpicnum;char shade;unsigned char pal,xrepeat,yrepeat,xpanning,ypanning;short lotag,hitag,extra;};
extern struct wall_record walls[8192];
extern short tile_width[9216],tile_height[9216];
extern long yxaspect,windowx1,windowy1,windowx2,windowy2;
void draw_line(long,long,long,long,unsigned char);
#pragma aux draw_line modify exact [eax ebx ecx edx]
void register_kill_info(long,long,long);
#pragma aux register_kill_info modify exact [eax edx]
void randomize_hunt_target(short);
#pragma aux randomize_hunt_target modify exact [eax]
void arrow_notice(long);
#pragma aux arrow_notice modify exact [eax]
void add_range_score(unsigned);
#pragma aux add_range_score modify exact [eax]
void set_current_hunt_score(unsigned);
#pragma aux set_current_hunt_score modify exact [eax]
extern const char target_hit_sprite_label[],target_hit_player_label[],target_hit_sector_label[],target_hit_sector_error[];
int abs(int);
#pragma intrinsic(abs)

long target_abs(short);
#pragma aux target_abs = "cwde" "test eax,eax" "jns abs_done" "neg eax" "abs_done:" parm nomemory [ax] value [eax] modify exact [eax];
void hit_range_target(short index) {
 unsigned score;long velocity;
 check_sprite(index,target_hit_sprite_label);check_player(myconnectindex,target_hit_player_label);
 if(range_state!=0) return;

 if(sprites[(short)index].picnum==1076) {++range_hits;score=1;}
 else {
  if(sprites[(short)index].statnum!=808) return;
  switch(sprites[(short)index].picnum) {case 7110:score=1;break;case 7111:score=1;break;case 7112:score=4;break;default:return;}
  register_kill_info(sprites[(short)index].picnum,0,0);score+=target_abs(sprites[(short)index].xvel)/32;
  check_sector(sprites[(short)index].sectnum,target_hit_sector_label);
  switch(sectors[sprites[(short)index].sectnum].hitag) {
  case 2004:++score;break;case 2005:score+=2;break;case 2006:score+=4;break;
  case 2007:score+=8;break;case 2008:score+=16;break;default:print_notice(target_hit_sector_error);break;
  }
  switch(players[myconnectindex].range_weapon) {
  case 0:++score;break;case 1:score+=2;break;case 3:score=2;break;case 4:score+=3;break;
  }
  ((volatile unsigned char *)&sprites[(short)index].cstat)[1]|=0x80;((volatile unsigned char *)&sprites[(short)index].cstat)[1]&=0xfe;
  player_sound(87,players[myconnectindex].i);randomize_hunt_target(index);sprites[(short)index].extra=1;
  if(score>18) arrow_notice(512);
  range_hits+=score;
 }
 add_range_score(score);set_current_hunt_score(range_hits);
}

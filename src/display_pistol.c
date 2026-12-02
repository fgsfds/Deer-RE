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

extern int pistol_state,pistol_loaded,pistol_ammo,pistol_bob,bow_state,bow_loaded,bow_ammo,bow_bob;
extern unsigned pistol_clock,pistol_bob_clock,bow_clock,bow_bob_clock;
extern int pistol_bob_x[8],pistol_bob_y[8],bow_bob_x[8],bow_bob_y[8];
extern struct weapon_frame pistol_frames[15],bow_frames[7];
extern long pistol_saved_ceiling[1024];
extern const char pistol_state_player[],pistol_empty_error[],bow_invalid_state[],bow_state_player[],bow_fire_player[],bow_fire_pointer[],pistol_fire_player[],pistol_fire_pointer[],pistol_hitsect_error[],pistol_hitsprite_label[],pistol_cstat_error[],pistol_hitsector_label[],pistol_rest_error[],pistol_render_state_error[],pistol_render_player_error[],pistol_bob_error[],bow_render_state_error[],bow_render_player_error[],bow_bob_error[];
int hunt_random(void);
#pragma aux hunt_random modify exact [eax]
int set_pistol_state(int);
#pragma aux set_pistol_state modify exact [eax]
int set_bow_state(int);
#pragma aux set_bow_state modify exact [eax]
void log_number(const char *,long);
#pragma aux log_number modify exact [eax]
void spawn_hunt_arrow(long);
#pragma aux spawn_hunt_arrow modify exact [eax]

void display_pistol(short player) {
 unsigned delay;long x,y,bx,by;
 if(pistol_state<0 || pistol_state>=15) {print_notice(pistol_render_state_error);return;}
 if(player<0 || player>numplayers) {print_notice(pistol_render_player_error);return;}
 if(players[player].moving || players[player].running) {
  delay=10;if(players[player].running) delay=5;
  if(totalclock-pistol_bob_clock>delay) {
   ++pistol_bob;if(pistol_bob>=8) pistol_bob=0;
   pistol_bob_clock=totalclock;
  }
 } else {
  if(pistol_bob) ++pistol_bob;
  if(pistol_bob>=8) pistol_bob=0;
 }
 if(pistol_bob>=8) {print_notice(pistol_bob_error);return;}
 draw_scope_reticle();
 bx=pistol_bob_x[pistol_bob];by=pistol_bob_y[pistol_bob];
 x=pistol_frames[pistol_state].x+bx;
 y=pistol_frames[pistol_state].y+by;
 rotate_sprite(x<<16,y<<16,0xa000,0,pistol_frames[pistol_state].tile,0,0,10,view_x1,view_y1,view_x2,view_y2);
 set_pistol_state(pistol_frames[pistol_state].next);
}

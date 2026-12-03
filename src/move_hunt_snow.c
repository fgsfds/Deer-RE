/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct player_record {
 char prefix[0x214];long posx,posy,posz,horiz;char gap224[0x20];long pyoff;
 char gap248[0x4c];short ang,oang,angvel,cursectnum;char gap29c[0x5c];short i;
 char gap2fa[0x319];long moving,running;char tail[8];
};
struct sprite_record { long x,y,z;short cstat,picnum;char shade;unsigned char pal,clipdist,filler,xrepeat,yrepeat;char xoffset,yoffset;short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra; };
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
void check_sprite_pointer(struct sprite_record *,const char *);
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

void move_hunt_snow(void) {
 int i,next,k,valid;short selected,sector;long x,y,z;
 struct player_record *ps;struct sprite_record *s;
 check_player_pointer(&players[screenpeek],snow_player_label);
 ps=&players[screenpeek];
 for(i=headspritestat[801];i>=0;i=next) {
  next=nextspritestat[i];s=&sprites[i];z=s->z+768;sector=s->sectnum;s->z=z;
  if(sector<0 || sector>=numsectors) print_notice(snow_sector_error);
  else if(s->z>sectors[sector].floorz) {
   x=ps->posx+(hunt_random()&16383)-8192;
   y=(hunt_random()&16383)+ps->posy-8192;
   selected=-1;z=-102400;
   for(k=0;k<numsectors;k++) {
    if(inside(x,y,k)) {
     if(k<0 || k>=numsectors) valid=0;else valid=1;
     if(valid) {selected=k;break;}
    }
   }
   if(selected>=0 && selected<numsectors) {
    s->x=x;s->y=y;s->z=z;change_sprite_sector(i,selected);
    if(selected!=s->sectnum) print_notice(snow_change_error);
   }
  }
 }
}

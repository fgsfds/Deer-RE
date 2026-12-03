/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct score_record { unsigned score; unsigned char initials[3], reserved[8]; };
struct hit_record { short sprite,tile; long value,spare[3]; };
struct sprite_record { long x,y,z; short cstat,tile; char shade; unsigned char pal,clipdist,filler,xrepeat,yrepeat; signed char xoffset,yoffset; short sectnum; char tail[18]; };
struct sector_record { char prefix[14]; short floorstat; char tail[24]; };
struct scope_record { short sprite; unsigned char xrepeat; };
extern struct score_record rank_one,rank_two,rank_three,rank_four,rank_five;
extern struct hit_record hits[];
extern struct sprite_record sprites[];
extern struct sector_record sectors[];
extern struct scope_record scope_sprites[];
extern short numsectors,tile_width[9216],tile_height[9216];
extern unsigned char *tile_data[9216],*framebuffer;
extern unsigned best_5635,best_4945,best_6658,best_4260,current_5635,current_4945,current_6658,current_4260,current_score;
extern unsigned new_rank,hit_count,count_5635,count_4945;
extern int rank_cursor;
extern unsigned char initials[3],last_scan;
extern volatile unsigned char keys[256];
extern volatile int totalclock;
extern int rank_clock,summary_tile,screen_width,screen_height,view_x1,view_y1,view_x2,view_y2;
extern int scope_prepared,scope_width,scope_height,scope_offset,view_width,view_height,scope_count,scope_cursor;
extern char *text_buffer;
extern const char top_five[],source_name[],character_format[],score_format[],exit_hint[],trip_heading[],best_heading[],deer_format[],boar_format[],turkey_format[],duck_format[],praise_high[],praise_mid[],praise_low[],praise_none[],range_format[],scope_error[];
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax]
int __cdecl format_text(char *,const char *,...);
#pragma aux (__cdecl) format_text modify exact [eax]
void draw_text(int,int,const char *,int);
#pragma aux draw_text modify exact [eax]
void menu_text(int,int,int,int,const char *);
#pragma aux menu_text modify exact [eax ebx ecx edx]
void rotate_sprite(long,long,long,long,long,long,long,long,long,long,long,long);
#pragma aux rotate_sprite modify exact [eax ebx ecx edx]
unsigned char read_initial_key(void);
#pragma aux read_initial_key modify exact [eax]
void edit_score_initials(void);
#pragma aux edit_score_initials modify exact [eax]
int hunt_random(void);
#pragma aux hunt_random modify exact [eax]
void load_best_scores(void);
#pragma aux load_best_scores modify exact [eax]
void allocate_tile(long,long,long);
#pragma aux allocate_tile modify exact [eax ebx edx]
void copy_tile_piece(long,long,long,long,long,long,long,long);
#pragma aux copy_tile_piece modify exact [eax ebx ecx edx]
void report_error(const char *);
#pragma aux report_error modify exact [eax]
void prepare_hunt_scope(void);
#pragma aux prepare_hunt_scope modify exact [eax]
extern int bytesperline;
typedef char score_stride_check[sizeof(struct score_record)==15?1:-1];
typedef char hit_stride_check[sizeof(struct hit_record)==20?1:-1];
typedef char sprite_stride_check[sizeof(struct sprite_record)==44?1:-1];
typedef char sector_stride_check[sizeof(struct sector_record)==40?1:-1];
typedef char scope_stride_check[sizeof(struct scope_record)==3?1:-1];

void draw_hunt_scope(int x,int y) {
 int i,j;unsigned char *src,*dst;
 if(!scope_prepared) prepare_hunt_scope();
 dst=tile_data[7050];
 if(dst && framebuffer) {
  src=framebuffer;
  for(i=0;i<scope_width;i++) for(j=0;j<scope_height;j++) {
   if(*dst!=255) *dst=src[scope_offset+i*bytesperline+j];
   ++dst;
  }
  rotate_sprite(x<<16,y<<16,0xe000,512,7050,0,0,6,view_x1,view_y1,view_x2,view_y2);
  rotate_sprite(x<<16,y<<16,0xe000,512,7050,-8,0,7,view_x1,view_y1,view_x2,view_y2);
  rotate_sprite(x<<16,y<<16,0x8000,0,7063,-24,0,35,view_x1,view_y1,view_x2,view_y2);
 }
}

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
#pragma aux draw_text modify exact [eax ebx ecx edx]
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

void edit_score_initials(void) {
 int changed=0,blink,spacing,x,y;
 unsigned char ch=read_initial_key();
 if(ch!=' ') {
  changed=1;
  switch(rank_cursor) {
  case 0:initials[0]=ch;break;
  case 1:initials[1]=ch;break;
  case 2:initials[2]=ch;break;
  }
 }
 blink=0;
 if(totalclock-rank_clock>30) { blink=1;rank_clock=totalclock; }
 spacing=18;x=100;
 menu_text(160,22,0,0,top_five);
 y=44;
 if(new_rank) {
  if(!blink || rank_cursor!=0) {
   debug_line((unsigned)source_name,482);
   format_text(text_buffer,character_format,initials[0]);
   draw_text(x+0,y+(new_rank-1)*spacing,text_buffer,0);
  }
  if(!blink || rank_cursor!=1) {
   debug_line((unsigned)source_name,486);
   format_text(text_buffer,character_format,initials[1]);
   draw_text(x+14,y+(new_rank-1)*spacing,text_buffer,0);
  }
  if(!blink || rank_cursor!=2) {
   debug_line((unsigned)source_name,490);
   format_text(text_buffer,character_format,initials[2]);
   draw_text(x+28,y+(new_rank-1)*spacing,text_buffer,0);
  }
  switch(new_rank) {
  case 1:
   rank_one.initials[0]=initials[0];
   rank_one.initials[1]=initials[1];
   rank_one.initials[2]=initials[2];
   break;
  case 2:
   rank_two.initials[0]=initials[0];
   rank_two.initials[1]=initials[1];
   rank_two.initials[2]=initials[2];
   break;
  case 3:
   rank_three.initials[0]=initials[0];
   rank_three.initials[1]=initials[1];
   rank_three.initials[2]=initials[2];
   break;
  case 4:
   rank_four.initials[0]=initials[0];
   rank_four.initials[1]=initials[1];
   rank_four.initials[2]=initials[2];
   break;
  case 5:
   rank_five.initials[0]=initials[0];
   rank_five.initials[1]=initials[1];
   rank_five.initials[2]=initials[2];
   break;
  }
 }
 if(new_rank!=1) {
  debug_line((unsigned)source_name,526);
  format_text(text_buffer,character_format,rank_one.initials[0]);
  draw_text(x+0,y+0*spacing,text_buffer,0);
  debug_line((unsigned)source_name,528);
  format_text(text_buffer,character_format,rank_one.initials[1]);
  draw_text(x+14,y+0*spacing,text_buffer,0);
  debug_line((unsigned)source_name,530);
  format_text(text_buffer,character_format,rank_one.initials[2]);
  draw_text(x+28,y+0*spacing,text_buffer,0);
 }
 debug_line((unsigned)source_name,533);
 format_text(text_buffer,score_format,rank_one.score);
 draw_text(x+74,y+0*spacing,text_buffer,0);
 if(new_rank!=2) {
  debug_line((unsigned)source_name,540);
  format_text(text_buffer,character_format,rank_two.initials[0]);
  draw_text(x+0,y+1*spacing,text_buffer,0);
  debug_line((unsigned)source_name,542);
  format_text(text_buffer,character_format,rank_two.initials[1]);
  draw_text(x+14,y+1*spacing,text_buffer,0);
  debug_line((unsigned)source_name,544);
  format_text(text_buffer,character_format,rank_two.initials[2]);
  draw_text(x+28,y+1*spacing,text_buffer,0);
 }
 debug_line((unsigned)source_name,547);
 format_text(text_buffer,score_format,rank_two.score);
 draw_text(x+74,y+1*spacing,text_buffer,0);
 if(new_rank!=3) {
  debug_line((unsigned)source_name,554);
  format_text(text_buffer,character_format,rank_three.initials[0]);
  draw_text(x+0,y+2*spacing,text_buffer,0);
  debug_line((unsigned)source_name,556);
  format_text(text_buffer,character_format,rank_three.initials[1]);
  draw_text(x+14,y+2*spacing,text_buffer,0);
  debug_line((unsigned)source_name,558);
  format_text(text_buffer,character_format,rank_three.initials[2]);
  draw_text(x+28,y+2*spacing,text_buffer,0);
 }
 debug_line((unsigned)source_name,561);
 format_text(text_buffer,score_format,rank_three.score);
 draw_text(x+74,y+2*spacing,text_buffer,0);
 if(new_rank!=4) {
  debug_line((unsigned)source_name,568);
  format_text(text_buffer,character_format,rank_four.initials[0]);
  draw_text(x+0,y+3*spacing,text_buffer,0);
  debug_line((unsigned)source_name,570);
  format_text(text_buffer,character_format,rank_four.initials[1]);
  draw_text(x+14,y+3*spacing,text_buffer,0);
  debug_line((unsigned)source_name,572);
  format_text(text_buffer,character_format,rank_four.initials[2]);
  draw_text(x+28,y+3*spacing,text_buffer,0);
 }
 debug_line((unsigned)source_name,575);
 format_text(text_buffer,score_format,rank_four.score);
 draw_text(x+74,y+3*spacing,text_buffer,0);
 if(new_rank!=5) {
  debug_line((unsigned)source_name,582);
  format_text(text_buffer,character_format,rank_five.initials[0]);
  draw_text(x+0,y+4*spacing,text_buffer,0);
  debug_line((unsigned)source_name,584);
  format_text(text_buffer,character_format,rank_five.initials[1]);
  draw_text(x+14,y+4*spacing,text_buffer,0);
  debug_line((unsigned)source_name,586);
  format_text(text_buffer,character_format,rank_five.initials[2]);
  draw_text(x+28,y+4*spacing,text_buffer,0);
 }
 debug_line((unsigned)source_name,589);
 format_text(text_buffer,score_format,rank_five.score);
 draw_text(x+74,y+4*spacing,text_buffer,0);
 if(keys[33] || keys[1]) { keys[33]=0;keys[1]=0;--rank_cursor; }
 else if(changed || keys[34] || keys[3]) { keys[34]=0;keys[3]=0;++rank_cursor; }
 if(rank_cursor<0) rank_cursor=2;
 if(rank_cursor>2) rank_cursor=0;
 if(new_rank) draw_text(86,146,exit_hint,0);
}

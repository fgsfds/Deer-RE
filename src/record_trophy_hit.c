/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct score_record { unsigned score; char initials[3], reserved[8]; };
struct hit_record { short sprite, tile; long value, spare[3]; };
struct sprite_record { long x,y,z; short cstat,tile; char shade; unsigned char pal,clipdist,filler,xrepeat,yrepeat; char tail[22]; };
extern unsigned best_5635,best_4945,best_6658,best_4260;
extern unsigned current_5635,current_4945,current_6658,current_4260;
extern unsigned current_score,new_rank,rank_cursor,rank_clock,totalclock,hit_count;
extern struct score_record rank_one,rank_two,rank_three,rank_four,rank_five;
extern struct hit_record hits[];
extern struct sprite_record sprites[];
extern const char score_file[],save_open_error[],save_write_error[],load_open_error[],load_read_error[],hit_index_label[],hit_pointer_label[],copy_error[];
int __cdecl open_scores(const char *,int,...);
#pragma aux (__cdecl) open_scores modify exact [eax]
long seek_scores(int,long,int);
#pragma aux seek_scores modify exact [eax ebx edx]
int write_scores(int,void *,unsigned);
#pragma aux write_scores modify exact [eax ebx edx]
int read_scores(int,void *,unsigned);
#pragma aux read_scores modify exact [eax ebx edx]
int close_scores(int);
#pragma aux close_scores modify exact [eax]
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void check_sprite(short,const char *);
#pragma aux check_sprite modify exact [eax]
void check_sprite_pointer(void *,const char *);
#pragma aux check_sprite_pointer modify exact [eax]
int hunt_random(void);
#pragma aux hunt_random modify exact [eax]
void copy_score_record(struct score_record *,struct score_record *);
#pragma aux copy_score_record modify exact [eax]
void insert_high_score(void);
#pragma aux insert_high_score modify exact [eax]
void set_hunt_menu(int);
#pragma aux set_hunt_menu modify exact [eax]

extern int level_number;
extern unsigned count_5635,count_4945;
extern const char trophy_index_label[],trophy_pointer_label[];
int has_trophy_hit(short);
#pragma aux has_trophy_hit modify exact [eax]
int is_trophy_eligible(unsigned,int);
#pragma aux is_trophy_eligible modify exact [eax]
int random_score_fraction(int,int);
#pragma aux random_score_fraction modify exact [eax]
void show_trophy_score(short,long,long);
#pragma aux show_trophy_score modify exact [eax ebx edx]
void hunt_quote(int);
#pragma aux hunt_quote modify exact [eax]
void record_trophy_hit(short index,int weapon) {
 long size,value,count=0;
 check_sprite(index,trophy_index_label);
 check_sprite_pointer(&sprites[index],trophy_pointer_label);
 if(level_number>3 || (sprites[index].cstat&32768)) return;
 switch(sprites[index].tile) {
 case 4945:case 5635:case 6658:case 4260:break;
 default:hunt_quote(4);return;
 }
 if(has_trophy_hit(index)) return;
 if(!is_trophy_eligible(sprites[index].tile,weapon)) return;
 if(hit_count<20) {
  hits[hit_count].sprite=index;hits[hit_count].tile=sprites[index].tile;
  size=sprites[index].yrepeat*sprites[index].xrepeat;value=size/40;
  switch(sprites[index].tile) {
  case 5635:
   hits[hit_count].value=value-2;
   if(hits[hit_count].value<2) hits[hit_count].value=2;
   hits[hit_count].value+=2;
   if(hits[hit_count].value>current_5635) current_5635=hits[hit_count].value;
   count=++count_5635;break;
  case 4945:
   hits[hit_count].value=size;
   hits[hit_count].value+=125;
   hits[hit_count].value+=random_score_fraction(30,125);
   hits[hit_count].value+=random_score_fraction(10,100);
   if(hits[hit_count].value>350) hits[hit_count].value=348;
   if(hits[hit_count].value>current_4945) current_4945=hits[hit_count].value;
   count=++count_4945;break;
  case 4260:
   hits[hit_count].value=value;
   hits[hit_count].value+=random_score_fraction(4,125);
   hits[hit_count].value-=3;
   if(hits[hit_count].value<2) hits[hit_count].value=2;
   count=++current_4260;break;
  case 6658:
   hits[hit_count].value=size/16;
   hits[hit_count].value+=random_score_fraction(10,125);
   if(hits[hit_count].value<8) hits[hit_count].value=8;
   count=++current_6658;break;
  }
  show_trophy_score(hits[hit_count].tile,hits[hit_count].value,count);
  ++hit_count;
 }
 hunt_quote(8);
}

/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct score_record { unsigned score; char initials[3], reserved[8]; };
struct hit_record { short sprite, tile; long value, spare[3]; };
struct sprite_record { char prefix[14]; short tile; char tail[28]; };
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

int is_trophy_eligible(unsigned tile,int weapon) {
 int r=hunt_random()&255;
 switch(tile) {
 case 4945:
  if(weapon==0 && r>64) return 0;
  if(weapon==6 && r>80) return 0;
  if(weapon==2 && r>128) return 0;
  return 1;
 case 5635:
  if(weapon==6 && r>128) return 0;
 case 6658:case 4260:return 1;
 }
 return 0;
}

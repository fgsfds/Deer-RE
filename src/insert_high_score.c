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

void insert_high_score(void) {
 struct score_record first,second,third,fourth,fifth;
 new_rank=0;rank_cursor=0;rank_clock=totalclock;
 if(current_score>rank_one.score) {
  first.score=current_score;
  copy_score_record(&rank_one,&second);copy_score_record(&rank_two,&third);
  copy_score_record(&rank_three,&fourth);copy_score_record(&rank_four,&fifth);
  new_rank=1;
 } else if(current_score>rank_two.score) {
  copy_score_record(&rank_one,&first);second.score=current_score;
  copy_score_record(&rank_two,&third);copy_score_record(&rank_three,&fourth);
  copy_score_record(&rank_four,&fifth);new_rank=2;
 } else if(current_score>rank_three.score) {
  copy_score_record(&rank_one,&first);copy_score_record(&rank_two,&second);
  third.score=current_score;copy_score_record(&rank_three,&fourth);
  copy_score_record(&rank_four,&fifth);new_rank=3;
 } else if(current_score>rank_four.score) {
  copy_score_record(&rank_one,&first);copy_score_record(&rank_two,&second);
  copy_score_record(&rank_three,&third);fourth.score=current_score;
  copy_score_record(&rank_four,&fifth);new_rank=4;
 } else if(current_score>rank_five.score) {
  copy_score_record(&rank_one,&first);copy_score_record(&rank_two,&second);
  copy_score_record(&rank_three,&third);copy_score_record(&rank_four,&fourth);
  new_rank=5;fifth.score=current_score;
 }
 if(new_rank) {
  copy_score_record(&first,&rank_one);copy_score_record(&second,&rank_two);
  copy_score_record(&third,&rank_three);copy_score_record(&fourth,&rank_four);
  copy_score_record(&fifth,&rank_five);
 }
}

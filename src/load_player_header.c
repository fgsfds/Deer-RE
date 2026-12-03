/* Deer diagnostic stub; preserves its original behavior. */
extern char notice_load_player_header[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int load_player_header(int spot,int *volume,int *level,int *skill,char *name)
{
 print_notice(notice_load_player_header);
 return 0;
}

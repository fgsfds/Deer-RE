/* Deer diagnostic stub; preserves its original behavior. */
extern char notice_find_other_player_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int find_other_player_notice(void)
{
 print_notice(notice_find_other_player_notice);
 return 0;
}

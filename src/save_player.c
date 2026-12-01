/* Deer diagnostic stub; preserves its original behavior. */
extern char notice_save_player[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int save_player(void)
{
 print_notice(notice_save_player);
 return 0;
}

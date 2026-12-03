/* Deer diagnostic stub; preserves its original behavior. */
extern char notice_load_player[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int load_player(void)
{
 print_notice(notice_load_player);
 return 0;
}

/* Deer diagnostic stub; preserves its original behavior. */
extern char notice_actor_hit_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int actor_hit_notice(void)
{
 print_notice(notice_actor_hit_notice);
 return 0;
}

/* Deer diagnostic stub; preserves its original behavior. */
extern char notice_check_hit_wall_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void check_hit_wall_notice(void)
{
 print_notice(notice_check_hit_wall_notice);
}

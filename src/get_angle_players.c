/* Deer diagnostic stub; preserves its original behavior. */
extern char notice_get_angle_players[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void get_angle_players(void)
{
 print_notice(notice_get_angle_players);
}

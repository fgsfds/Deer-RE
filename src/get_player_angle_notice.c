/* Deer diagnostic stub; preserves its original behavior. */
extern char notice_get_player_angle_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int get_player_angle_notice(void)
{
 print_notice(notice_get_player_angle_notice);
 return 0;
}

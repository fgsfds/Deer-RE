/* Deer diagnostic stub; preserves its original behavior. */
extern char notice_move_respawns_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void move_respawns_notice(void)
{
 print_notice(notice_move_respawns_notice);
}

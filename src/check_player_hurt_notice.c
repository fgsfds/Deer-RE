/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_check_player_hurt_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void check_player_hurt_notice(void)
{
    print_notice(notice_check_player_hurt_notice);
}

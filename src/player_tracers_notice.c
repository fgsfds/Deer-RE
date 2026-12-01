/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_player_tracers_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void player_tracers_notice(long arg0,long arg1,long arg2,long arg3,long arg4,long arg5,long arg6)
{
    print_notice(notice_player_tracers_notice);
}

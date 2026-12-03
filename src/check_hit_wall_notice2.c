/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_check_hit_wall_notice2[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void check_hit_wall_notice2(long arg0,long arg1,long arg2,long arg3,long arg4,long arg5)
{
    print_notice(notice_check_hit_wall_notice2);
}

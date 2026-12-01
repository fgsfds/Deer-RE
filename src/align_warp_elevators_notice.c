/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_align_warp_elevators_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void align_warp_elevators_notice(void)
{
    print_notice(notice_align_warp_elevators_notice);
}

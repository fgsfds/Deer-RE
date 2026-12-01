/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_activate_by_sector_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void activate_by_sector_notice(void)
{
    print_notice(notice_activate_by_sector_notice);
}

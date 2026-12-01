/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_operate_forcefields_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void operate_forcefields_notice(void)
{
    print_notice(notice_operate_forcefields_notice);
}

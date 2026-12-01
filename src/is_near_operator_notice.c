/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_is_near_operator_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
char is_near_operator_notice(void)
{
    print_notice(notice_is_near_operator_notice);
    return 0;
}

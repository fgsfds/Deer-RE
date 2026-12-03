/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_animate_walls_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void animate_walls_notice(void)
{
    print_notice(notice_animate_walls_notice);
}

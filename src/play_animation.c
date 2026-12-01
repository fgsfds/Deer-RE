/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_play_animation[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
int play_animation(void)
{
    print_notice(notice_play_animation);
    return 0;
}

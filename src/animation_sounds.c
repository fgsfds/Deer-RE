/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_animation_sounds[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void animation_sounds(void)
{
    print_notice(notice_animation_sounds);
}

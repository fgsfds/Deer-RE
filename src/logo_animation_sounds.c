/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_logo_animation_sounds[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void logo_animation_sounds(void)
{
    print_notice(notice_logo_animation_sounds);
}

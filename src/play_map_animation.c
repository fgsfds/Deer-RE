/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_play_map_animation[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void play_map_animation(void)
{
    print_notice(notice_play_map_animation);
}

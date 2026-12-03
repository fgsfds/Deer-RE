/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_check_hit_sprite_notice2[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void check_hit_sprite_notice2(void)
{
    print_notice(notice_check_hit_sprite_notice2);
}

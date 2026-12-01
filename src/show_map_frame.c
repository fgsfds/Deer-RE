/* Deer diagnostic entry; preserves its original return and stack ABI. */
extern char notice_show_map_frame[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void show_map_frame(void)
{
    print_notice(notice_show_map_frame);
}

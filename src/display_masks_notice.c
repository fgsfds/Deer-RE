/* Preserve the original Deer input entry behavior. */
extern char notice_display_masks_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void display_masks_notice(void)
{
    print_notice(notice_display_masks_notice);
}

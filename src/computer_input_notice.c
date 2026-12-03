/* Preserve the original Deer input entry behavior. */
extern char notice_computer_input_notice[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void computer_input_notice(void)
{
    print_notice(notice_computer_input_notice);
}

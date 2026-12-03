/* Deer diagnostic stub; preserves its original behavior. */
extern char notice_save_temp[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void save_temp(void)
{
 print_notice(notice_save_temp);
}

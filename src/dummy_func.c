/* Deer diagnostic stub; preserves its original behavior. */
extern char notice_dummy_func[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void dummy_func(void)
{
 print_notice(notice_dummy_func);
}

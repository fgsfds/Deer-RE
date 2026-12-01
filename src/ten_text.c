/* Deer diagnostic stub; preserves its original behavior. */
extern char notice_ten_text[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void ten_text(void)
{
 print_notice(notice_ten_text);
}

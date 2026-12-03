extern const char inventory_notice[];
extern void print_notice(const char *);
#pragma aux print_notice parm [eax] modify exact [eax]
void check_available_inventory(void)
{
    print_notice(inventory_notice);
}

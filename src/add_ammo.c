extern const char add_ammo_notice[];
extern void print_notice(const char *);
#pragma aux print_notice parm [eax] modify exact [eax]
void add_ammo(void)
{
    print_notice(add_ammo_notice);
}

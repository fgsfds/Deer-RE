extern const char add_weapon_notice[];
extern void print_notice(const char *);
#pragma aux print_notice parm [eax] modify exact [eax]
void add_weapon(void)
{
    print_notice(add_weapon_notice);
}

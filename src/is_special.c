extern unsigned short line_number;
unsigned char is_special(unsigned char ch);
#pragma aux is_special parm [eax] value [al] modify exact [eax]
unsigned char is_special(unsigned char ch)
{
    if (ch == 10) {
        ++line_number;
        return 1;
    }
    if (ch == 32 || ch == 13)
        return 1;
    return 0;
}

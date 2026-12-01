extern unsigned char character_class[];
unsigned char is_alt_token(unsigned char ch);
#pragma aux is_alt_token parm [eax] value [al] modify exact [eax]
unsigned char is_alt_token(unsigned char ch)
{
    if ((character_class[(unsigned char)(ch + 1)] & 0xe0) ||
        ch == '{' || ch == '}' || ch == '/' || ch == '*' ||
        ch == '-' || ch == '_' || ch == '.')
        return 1;
    return 0;
}

/* Report an Escape release once after observing a press. */
extern unsigned char escape_key;
extern int escape_latch;
int escape_key_released(void)
{
 if(escape_key){escape_latch=1;return 0;}
 if(escape_latch){escape_latch=0;return 1;}
 return 0;
}

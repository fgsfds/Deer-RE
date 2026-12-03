typedef unsigned int uint32;
struct cache_entry {
    int length;
    unsigned char *lock;
    uint32 reserved;
};
extern struct cache_entry cache_entries[];
extern int cache_count;
extern const char source_name[], cache_format[];
extern char temporary_buffer[];
void __pascal debug_line(uint32 file, uint32 line);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
uint32 __cdecl format_text(uint32 destination, uint32 format, ...);
#pragma aux format_text modify exact [eax ebx ecx edx]
void print_text(int x, int y, int color, int scale, char *text, int flags);
#pragma aux print_text parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
void cache_display(void)
{
    short i;
    short y = 0;
    for (i = 0; i < cache_count; ++i) {
        if (*cache_entries[i].lock >= 200) {
            debug_line((uint32)source_name, 909);
            format_text((uint32)temporary_buffer, (uint32)cache_format,
                        i, cache_entries[i].length, *cache_entries[i].lock);
            print_text(0, y, 31, -1, temporary_buffer, 1);
            y += 6;
        }
    }
}

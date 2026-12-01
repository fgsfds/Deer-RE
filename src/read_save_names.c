typedef unsigned int uint32;
extern char save_filename[];
extern const char read_binary[], source_file[];
extern char save_names[][22];
// No instructions are emitted; preserve the observed filename register lifetime.
char *path_in_edi(char *path);
#pragma aux path_in_edi = parm [edi] value [edi] modify exact [];
void __pascal debug_line(uint32 file, uint32 line);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
void *file_open(char *filename, const char *mode);
#pragma aux file_open parm [eax] [edx] value [eax] modify exact [eax ebx ecx edx]
void file_close(void *handle);
#pragma aux file_close parm [eax] modify exact [eax ebx ecx edx]
uint32 read_data(void *destination, uint32 size, uint32 count, void *handle);
#pragma aux read_data parm [eax] [edx] [ebx] [ecx] value [eax] modify exact [eax ebx ecx edx]
void read_save_names(void)
{
    short slot;
    char *filename = path_in_edi(save_filename);
    void *handle;
    uint32 header;
    for (slot = 0; slot < 10; ++slot) {
        filename[4] = (char)(slot + '0');
        debug_line((uint32)source_file, 511);
        handle = file_open(save_filename, read_binary);
        if (handle) {
            read_data(&header, 4, 1, handle);
            if (header != 108)
                break;
            read_data(&header, 4, 1, handle);
            read_data(save_names[slot], 19, 1, handle);
            debug_line((uint32)source_file, 517);
            file_close(handle);
        }
    }
}

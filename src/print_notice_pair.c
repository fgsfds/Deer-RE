/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern void *log_file;
extern const char source_name[],pair_format[];
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
int __cdecl print_file(void *,const char *,...);
#pragma aux (__cdecl) print_file modify exact [eax ebx ecx edx]
void print_notice_pair(const char *a,const char *b) {
    if(log_file) {
        debug_line((unsigned)source_name,106);
        print_file(log_file,pair_format,a,b);
    }
}

/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern void *log_file;
extern const char source_name[],notice_format[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
int __cdecl print_file(void *,const char *,...);
#pragma aux (__cdecl) print_file modify exact [eax ebx ecx edx]
void flush_log(void);
#pragma aux flush_log modify exact [eax]
void print_notice(const char *text) {
    if(log_file) {
        debug_line((unsigned)source_name,97);
        print_file(log_file,notice_format,text);
        flush_log();
    }
}

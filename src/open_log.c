/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern void *log_file;
extern const char source_name[],open_mode[],log_name[];
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
void *open_file(const char *,const char *);
#pragma aux open_file modify exact [eax edx]
void open_log(void) {
    debug_line((unsigned)source_name,80);
    log_file=open_file(log_name,open_mode);
}

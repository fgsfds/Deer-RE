/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern void *log_file;
extern const char source_name[];
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
int close_file(void *);
#pragma aux close_file modify exact [eax]
void close_log(void) {
    if(log_file) {
        debug_line((unsigned)source_name,87);
        close_file(log_file);
        log_file=0;
    }
}

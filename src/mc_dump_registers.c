/* Restored from the pinned MemCheck diagnostic instructions; see docs/RDH.md. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned uint32;
struct mc_allocation {uint32 address;uint16 flags;uint32 tag,size;const char *file;uint32 line;};
typedef char allocation_size_check[sizeof(struct mc_allocation)==22?1:-1];
union mc_eflags {uint32 value;struct {uint8 low,high,pad0,pad1;} bytes;};
struct mc_register_snapshot {uint32 eax,ebx,ecx,edx,esi,edi,ebp,esp;uint16 cs,ds,es,fs,gs,ss;volatile union mc_eflags flags;};
typedef char snapshot_size_check[sizeof(struct mc_register_snapshot)==48?1:-1];
struct mc_options_block {uint32 magic;uint8 options[52];};
typedef char options_size_check[sizeof(struct mc_options_block)==56?1:-1];
extern struct mc_register_snapshot mc_registers;
extern uint32 mc_exception_number,mc_exception_ip;
extern uint16 mc_exception_cs;
extern char mc_selector_buffer[];
extern char *mc_environment,*mc_msg_options;
extern uint32 mc_runtime_setting;
extern struct mc_allocation *mc_active_record;
extern struct mc_allocation mc_report_record;
extern uint8 mc_report_phase,mc_guard_width,mc_severity;
extern uint32 mc_leak_count,mc_leaked_bytes,mc_total_removed;
extern char *mc_source_role,*mc_msg_allocation,*mc_msg_leak1,*mc_msg_leak2,*mc_msg_leak3;
extern char *mc_operation_names[];
uint32 __cdecl mc_selector_limit(uint32);
char *mc_copy_text(char *,const char *);
#pragma aux mc_copy_text modify exact [eax edx]
int __cdecl mc_format_text(char *,const char *,...);
#pragma aux (__cdecl) mc_format_text modify exact [eax]
void __pascal mc_set_source(const char *,uint32);
int __cdecl mc_console_printf(const char *,...);
int __cdecl mc_log_printf(const char *,...);
int mc_log_flush(void);
#pragma aux mc_log_flush modify exact [eax edx]
void mc_log_summary(void);
#pragma aux mc_log_summary modify exact [eax ebx ecx edx]
void mc_exception_context(void);
#pragma aux mc_exception_context modify exact [eax ebx ecx edx]
uint32 mc_logging_enabled(void);
#pragma aux mc_logging_enabled modify exact [eax]
uint32 mc_is_suppressed(void);
#pragma aux mc_is_suppressed modify exact [eax]
char *mc_current_file(void);
#pragma aux mc_current_file modify exact [eax]
uint32 mc_current_line(void);
#pragma aux mc_current_line modify exact [eax]
uint32 __pascal mc_dump_stack(const char *);
void __cdecl mc_runtime_label(const char *,...);
char *mc_get_environment(const char *);
#pragma aux mc_get_environment modify exact [eax]
int mc_compare_strings(const char *,const char *);
#pragma aux mc_compare_strings modify exact [eax edx]
char *mc_find_character(const char *,uint32);
#pragma aux mc_find_character modify exact [eax edx]
void mc_copy_far_text(char __far *,const char __far *);
#pragma aux mc_copy_far_text parm [eax dx] [ebx cx] modify exact [eax ebx ecx edx]
int __cdecl mc_io_open(const char *,uint32,...);
#pragma aux (__cdecl) mc_io_open modify exact [eax]
int mc_io_read(int,void *,uint32);
#pragma aux mc_io_read modify exact [eax edx ebx]
int mc_io_close(int);
#pragma aux mc_io_close modify exact [eax edx ebx]
void mc_write_bytes(void *,const void *,uint32);
#pragma aux mc_write_bytes modify exact [eax edx ebx]
uint32 mc_time(void *);
#pragma aux mc_time modify exact [eax]
void __pascal mc_raise(uint32);
#pragma aux (__pascal) mc_raise modify exact [eax ecx]
char *__pascal mc_record_text(struct mc_allocation *);
uint32 __pascal mc_check_guards(struct mc_allocation *,const char *,uint8);
void __cdecl mc_report(const char *,...);
uint32 mc_tree_first(void);
#pragma aux mc_tree_first modify exact [eax edx]
uint32 __pascal mc_tree_step(struct mc_allocation *);
#pragma aux (__pascal) mc_tree_step modify exact [eax edx]
void mc_finish_tree_iteration(void);
#pragma aux mc_finish_tree_iteration modify exact []
char *mc_selector_description(uint32);
#pragma aux mc_selector_description modify exact [eax]
void mc_dump_registers(void);
#pragma aux mc_dump_registers modify exact [eax]
int __cdecl mc_read_options_block(const char *,void *,uint16);
int mc_load_options_file(const char *,void *);
#pragma aux mc_load_options_file modify exact [eax edx]
void mc_wait_tick(void);
#pragma aux mc_wait_tick modify exact [eax]
uint32 __pascal mc_is_free_operation(uint8);
#pragma aux (__pascal) mc_is_free_operation modify exact [eax]
uint32 __pascal mc_reportable_record(struct mc_allocation *);
#pragma aux (__pascal) mc_reportable_record modify exact [eax edx ebx]
uint32 mc_report_one_allocation(void);
#pragma aux mc_report_one_allocation modify exact [eax ebx ecx edx]
extern char mc_s_89a0[];
extern char mc_s_89b1[];
extern char mc_s_89b6[];
extern char mc_s_89be[];
extern char mc_s_89e7[];
extern char mc_s_8a10[];
extern char mc_s_8a39[];
extern char mc_s_8a55[];
extern char mc_s_8a71[];
extern char mc_s_8a8d[];
extern char mc_s_8aa9[];
extern char mc_s_8ac5[];
extern char mc_s_8ae1[];
extern char mc_s_8b21[];
extern char mc_s_8b6e[];
extern char mc_s_8bae[];
extern char mc_s_8bc4[];
extern char mc_s_8bc7[];
extern char mc_s_8bcd[];
extern char mc_s_8bef[];
extern char mc_s_8c14[];
extern char mc_s_8c61[];
extern char mc_s_8c8d[];
extern char mc_s_8ca0[];
extern char mc_s_8ca5[];
extern char mc_s_8ca9[];
void mc_dump_registers(void);
#pragma aux mc_dump_registers modify exact [eax]
#pragma aux (__cdecl) mc_selector_limit modify exact [eax ecx edx]
#pragma aux (__cdecl) mc_console_printf modify exact [eax ecx edx]
#pragma aux (__cdecl) mc_log_printf modify exact [eax ecx edx]
#pragma aux (__cdecl) mc_runtime_label modify exact [eax]
#pragma aux (__cdecl) mc_read_options_block modify exact [eax ecx edx]
#pragma aux (__cdecl) mc_report modify exact [eax ecx edx]
#pragma aux (__pascal) mc_set_source modify exact [eax ebx ecx edx]
#pragma aux (__pascal) mc_dump_stack modify exact [eax ebx ecx edx]
#pragma aux (__pascal) mc_record_text modify exact [eax ebx ecx edx]
#pragma aux (__pascal) mc_check_guards modify exact [eax ebx ecx edx]


void mc_dump_registers(void) {
 mc_set_source(mc_s_89b6,92);mc_console_printf(mc_s_89be,mc_registers.eax,mc_registers.ebx,mc_registers.ecx);
 mc_set_source(mc_s_89b6,95);mc_console_printf(mc_s_89e7,mc_registers.edx,mc_registers.esi,mc_registers.edi);
 mc_set_source(mc_s_89b6,98);mc_console_printf(mc_s_8a10,mc_exception_ip,mc_registers.esp,mc_registers.ebp);
 mc_set_source(mc_s_89b6,101);mc_console_printf(mc_s_8a39,(uint32)mc_registers.cs,mc_selector_description(mc_registers.cs));
 mc_set_source(mc_s_89b6,104);mc_console_printf(mc_s_8a55,(uint32)mc_registers.ds,mc_selector_description(mc_registers.ds));
 mc_set_source(mc_s_89b6,107);mc_console_printf(mc_s_8a71,(uint32)mc_registers.es,mc_selector_description(mc_registers.es));
 mc_set_source(mc_s_89b6,110);mc_console_printf(mc_s_8a8d,(uint32)mc_registers.fs,mc_selector_description(mc_registers.fs));
 mc_set_source(mc_s_89b6,113);mc_console_printf(mc_s_8aa9,(uint32)mc_registers.gs,mc_selector_description(mc_registers.gs));
 mc_set_source(mc_s_89b6,116);mc_console_printf(mc_s_8ac5,(uint32)mc_registers.ss,mc_selector_description(mc_registers.ss));
 mc_set_source(mc_s_89b6,0x77);mc_console_printf(mc_s_8ae1,(mc_registers.flags.bytes.high&8)!=0,(mc_registers.flags.bytes.high&4)!=0,(mc_registers.flags.bytes.high&2)!=0,(mc_registers.flags.bytes.high&1)!=0,(mc_registers.flags.bytes.low&128)!=0,(mc_registers.flags.bytes.low&64)!=0,(mc_registers.flags.bytes.low&16)!=0,(mc_registers.flags.bytes.low&4)!=0,(mc_registers.flags.bytes.low&1)!=0);
}

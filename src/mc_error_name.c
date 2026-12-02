/* Restored from the pinned MemCheck diagnostic instructions; see docs/RDH.md. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned uint32;
extern uint8 mc_extra_flags,mc_enabled,mc_suppressed,mc_severity;
extern uint32 mc_allocation_sequence,mc_total_added,mc_total_removed,mc_add_count,mc_remove_count,mc_error_bits_value,mc_leaked_bytes;
extern char *mc_error_names[];
extern char mc_s_8d14[],mc_s_8d20[],mc_s_8ed2[];
extern char mc_s_9014[],mc_s_9017[],mc_s_9026[],mc_s_9034[],mc_s_9045[];
extern char mc_s_b895[],mc_s_b8c6[],mc_s_b8dc[],mc_s_b8e6[],mc_s_b8f1[],mc_s_b920[];
extern uint32 mc_trace_last_offset;
extern uint16 mc_trace_last_selector;
extern short mc_trace_repeat_count,mc_trace_depth;
extern int mc_trace_limit;
extern char *mc_trace_comment;
int __cdecl mc_log_printf(const char *,...);
#pragma aux (__cdecl) mc_log_printf modify exact [eax ecx edx]
int mc_log_flush(void);
#pragma aux mc_log_flush modify exact [eax edx]
void mc_stack_trace(void);
#pragma aux mc_stack_trace modify exact [eax ebx ecx edx]
uint32 mc_logging_enabled(void);
#pragma aux mc_logging_enabled modify exact [eax]
char *mc_context(void);
#pragma aux mc_context modify exact [eax ebx ecx edx]
uint32 mc_walk_frames(uint32,uint32);
#pragma aux mc_walk_frames modify exact [eax ebx ecx edx]
void mc_free(uint32);
#pragma aux mc_free modify exact [eax]
char *__pascal mc_error_name(uint32 error);
#pragma aux (__pascal) mc_error_name modify exact [eax]

char *__pascal mc_error_name(uint32 error) {if((int)error<20) return mc_error_names[error];return mc_s_8ed2;}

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
void __cdecl mc_trace_event(uint32 event,uint32 selector,uint32 far_selector,uint32 offset);
#pragma aux (__cdecl) mc_trace_event modify exact [eax ecx edx]

void __cdecl mc_trace_event(uint32 event,uint32 selector,uint32 far_selector,uint32 offset) {
 uint32 frame_selector=selector;
 switch((uint16)event) {
 case 0x80: {
  mc_log_printf(mc_s_9014,mc_s_b895);
  if(mc_logging_enabled()) mc_log_printf(mc_s_9017,mc_context());
  mc_log_printf(mc_s_9026,mc_trace_comment);
  mc_trace_depth=0;mc_trace_repeat_count=0;mc_trace_last_selector=0;mc_trace_last_offset=0;return;
 }
 case 0x81: {mc_log_printf(mc_s_9014,mc_s_b8c6);mc_log_flush();return;}
 case 1: frame_selector=far_selector;
 case 2: {
  ++mc_trace_depth;
  if((int)mc_trace_depth<mc_trace_limit) {
   if((uint16)frame_selector==mc_trace_last_selector && offset==mc_trace_last_offset) ++mc_trace_repeat_count;
   else {if(mc_trace_repeat_count>2) mc_log_printf(mc_s_9034,mc_s_b8e6,(int)mc_trace_repeat_count-2);mc_trace_repeat_count=0;}
   if(mc_trace_repeat_count<=2) mc_log_printf(mc_s_9045,mc_s_b8dc,(uint32)(uint16)frame_selector,offset,(uint16)event==1?0x46:0x4e);
   else --mc_trace_depth;
   mc_trace_last_selector=(uint16)frame_selector;mc_trace_last_offset=offset;
  } else if((int)mc_trace_depth==mc_trace_limit) mc_log_printf(mc_s_b8f1,(int)mc_trace_depth);
  return;
 }
 default: mc_log_printf(mc_s_b920);
 }
}

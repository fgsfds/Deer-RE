/* Restored from the pinned MemCheck trace and validation instructions; see docs/RDH.md. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned uint32;
struct mc_allocation {uint32 address;uint16 flags;uint32 tag,size;const char *file;uint32 line;};
typedef char allocation_size_check[sizeof(struct mc_allocation)==22?1:-1];
typedef void mc_operation_callback(void);
#pragma aux mc_operation_callback modify exact [eax ebx ecx edx]
typedef void __cdecl mc_buffer_callback(uint32,uint32,uint32);
extern uint8 mc_last_operation;
extern uint8 mc_stack_state;
extern mc_operation_callback * mc_begin_callback;
extern mc_operation_callback * mc_end_callback;
extern mc_buffer_callback * mc_checked_callback;
extern uint8 mc_callback_depth;
extern uint32 mc_operation_count;
extern uint8 mc_trace_flags;
extern uint8 mc_enabled;
extern uint8 mc_depth;
extern uint8 mc_suppressed;
extern uint8 mc_flags0;
extern uint8 mc_flags1;
extern uint8 mc_initialized;
extern uint32 mc_heap_pending;
extern uint32 mc_heap_busy;
extern uint8 mc_operation;
extern struct mc_allocation * mc_active_record;
extern uint32 mc_last_source;
extern uint32 mc_limit;
extern uint32 mc_stack_low;
extern uint32 mc_stack_high;
extern uint8 mc_guard_width;
extern uint8 mc_severity;
extern uint32 mc_checking;
extern uint32 mc_status;
extern uint32 mc_realloc_count;
extern char *mc_source_role;
extern char *mc_destination_role;
extern char *mc_msg_bounds;
extern char *mc_msg_allocation;
extern char *mc_msg_nomemory;
extern char *mc_msg_stack;
extern char *mc_msg_stack_detail;
extern char *mc_msg_frame;
extern char *mc_msg_overlap;
extern char *mc_msg_overlap_detail;
extern char *mc_msg_limit;
extern char *mc_msg_pointer;
extern char *mc_operation_names[];

void mc_heap_trace(void);
#pragma aux mc_heap_trace modify exact [eax ebx ecx edx]
void mc_stack_trace(void);
#pragma aux mc_stack_trace modify exact [eax ebx ecx edx]
void mc_initialize_runtime(void);
#pragma aux mc_initialize_runtime modify exact [eax ebx ecx edx]
void __pascal mc_set_heap_mode(uint32);
void __pascal mc_raise(uint32);
char *mc_context(void);
#pragma aux mc_context modify exact [eax ebx ecx edx]
char *__pascal mc_record_text(struct mc_allocation *);
void __cdecl mc_report(const char *,...);
uint32 __pascal mc_check_guards(struct mc_allocation *,const char *,uint8);
uint32 __pascal mc_find_record(uint32,struct mc_allocation *);
uint32 __pascal mc_check_access(uint8,uint32,const char *);
uint32 __pascal mc_stack_boundary(uint32);
uint16 __pascal mc_stack_overlap(uint32,uint32,uint8);
#pragma aux (__pascal) mc_stack_overlap value [ax] modify exact [eax ebx ecx]
void mc_raw_shutdown(void);
#pragma aux mc_raw_shutdown modify exact [eax ebx ecx edx]
uint32 mc_raw_realloc(uint32,uint32);
#pragma aux mc_raw_realloc modify exact [eax ebx ecx edx]
uint32 mc_allocate(uint32);
#pragma aux mc_allocate modify exact [eax ebx ecx edx]
uint32 __pascal mc_lookup_allocation(uint32,uint8,struct mc_allocation *);
uint32 __pascal mc_remove_allocation(struct mc_allocation *);
uint32 __pascal mc_add_allocation(uint8,uint32,uint32);
void mc_begin_operation(void);
#pragma aux mc_begin_operation modify exact [eax ebx ecx edx]
void mc_end_operation(void);
#pragma aux mc_end_operation modify exact [eax ebx ecx edx]
uint8 mc_is_nested(void);
#pragma aux mc_is_nested value [al] modify exact [eax]
uint8 mc_is_active(void);
#pragma aux mc_is_active value [al] modify exact [eax]
uint8 mc_is_logging(void);
#pragma aux mc_is_logging value [al] modify exact [eax]
uint8 mc_is_checking(void);
#pragma aux mc_is_checking value [al] modify exact [eax]
void mc_ensure_initialized(void);
#pragma aux mc_ensure_initialized modify exact [eax]
void __pascal mc_enter(uint8);
#pragma aux (__pascal) mc_enter modify exact [eax ebx ecx edx]
void mc_leave(void);
#pragma aux mc_leave modify exact [eax ebx ecx edx]
void mc_enter_preserved(uint8);
#pragma aux mc_enter_preserved modify exact [eax]
void mc_leave_preserved(void);
#pragma aux mc_leave_preserved modify exact [eax]
uint32 __pascal mc_check_small_pointer(uint32,const char *,uint32);
#pragma aux (__pascal) mc_check_small_pointer modify exact [eax ebx ecx edx]
uint8 mc_in_stack(uint32);
#pragma aux mc_in_stack value [al] modify exact [eax]
uint32 __pascal mc_check_record_range(uint8,struct mc_allocation *,uint32,uint32);
#pragma aux (__pascal) mc_check_record_range modify exact [eax ebx ecx edx]
uint32 __pascal mc_check_buffers(uint32,uint32,uint32,uint32,uint32,struct mc_allocation *);
#pragma aux (__pascal) mc_check_buffers modify exact [eax ebx ecx edx]
void mc_trace_shutdown(void);
#pragma aux mc_trace_shutdown modify exact [eax ebx ecx edx]
uint32 mc_checked_realloc(uint32,uint32);
#pragma aux mc_checked_realloc modify exact [eax edx]

uint32 mc_checked_realloc(uint32 pointer,uint32 size) {
 struct mc_allocation record;uint32 result=0,total,old_suppressed;uint8 failed=0;int kind;
 mc_enter(20);
 if(!mc_is_active()) result=mc_raw_realloc(pointer,size);
 else {
  if(!pointer) {old_suppressed=mc_suppressed;mc_leave();if(old_suppressed!=mc_suppressed) ++mc_suppressed;return mc_allocate(size);}
  total=size+mc_guard_width*2;++mc_realloc_count;if(total>(uint32)-33) failed=1;
  kind=mc_lookup_allocation(pointer,20,&record);
  if(kind==1) {
   pointer-=mc_guard_width;result=mc_raw_realloc(pointer,total);if(!result) failed=1;
   if(!failed) {mc_trace_flags|=16;mc_remove_allocation(&record);failed=mc_add_allocation(20,result,total)!=0;result+=mc_guard_width;}
  } else if(kind==2) {result=mc_raw_realloc(pointer,size);if(!result) failed=1;}
  if(failed) {result=0;mc_raise(13);mc_report(mc_msg_nomemory,mc_context(),size,mc_realloc_count);}
 }
 mc_leave();return result;
}

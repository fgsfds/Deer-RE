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

uint32 mc_heap_trace(void);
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
uint32 mc_allocation_size(uint32);
#pragma aux mc_allocation_size modify exact [eax]
uint32 mc_raw_realloc(uint32,uint32);
#pragma aux mc_raw_realloc modify exact [eax ebx ecx edx]
uint32 mc_allocate(uint32);
#pragma aux mc_allocate modify exact [eax]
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
uint32 mc_checked_size(uint32);
#pragma aux mc_checked_size modify exact [eax]
uint32 mc_checked_realloc(uint32,uint32);
#pragma aux mc_checked_realloc modify exact [eax edx]


typedef void __cdecl mc_heap_callback(void *);
typedef void __cdecl mc_record_callback(uint32,struct mc_allocation *);
typedef uint32 __cdecl mc_bad_free_callback(uint32);
struct mc_heap_request {uint32 enable;uint32 *busy;uint32 reserved;};
extern mc_record_callback *mc_allocation_callback;
extern mc_bad_free_callback *mc_bad_free_handler;
extern uint8 mc_search_heap,mc_fill_character;
extern uint32 mc_add_count,mc_remove_count,mc_total_added,mc_total_removed,mc_live_bytes,mc_peak_bytes;
extern const char *mc_file;extern uint32 mc_line;
extern char *mc_normal_prefix,*mc_suppressed_prefix,*mc_nested_prefix,*mc_before_guard,*mc_after_guard,*mc_allocation_role;
extern char *mc_msg_tree,*mc_msg_invalid_free,*mc_msg_guard,*mc_msg_guard_detail;
extern char mc_context_buffer[];extern unsigned char mc_guard_pattern[];
uint32 mc_raw_allocate(uint32);
#pragma aux mc_raw_allocate modify exact [eax]
void mc_raw_free(uint32);
#pragma aux mc_raw_free modify exact [eax]
void __pascal mc_message(const char *);
void __pascal mc_diagnostic(const char *);
uint32 mc_string_length(const char *);
#pragma aux mc_string_length modify exact [eax ecx edx]
void mc_far_fill(void __far *,uint32,uint32);
#pragma aux mc_far_fill parm [eax dx] [ebx] [ecx] modify exact [eax ebx ecx edx]
void mc_copy_far(void __far *,const void __far *,uint32);
#pragma aux mc_copy_far parm routine [eax dx] [ebx cx] modify exact [eax ebx ecx edx]
int mc_compare_far(const void __far *,const void __far *,uint32);
#pragma aux mc_compare_far parm routine [eax dx] [ebx cx] modify exact [eax ebx ecx edx]
void mc_write_bytes(void *,const void *,uint32);
#pragma aux mc_write_bytes modify exact [eax ebx ecx edx]
int __cdecl mc_format_text(char *,const char *,...);
uint8 mc_current_operation(void);
#pragma aux mc_current_operation value [al] modify exact [eax]
char *__pascal mc_operation_name(uint32);
uint8 mc_slow_active(void);
#pragma aux mc_slow_active value [al] modify exact [eax]
uint32 __pascal mc_tree_insert(uint32,struct mc_allocation *);
uint32 __pascal mc_tree_delete(uint32);
uint32 __pascal mc_tree_find(uint32,struct mc_allocation *);
uint32 mc_tree_read_current(void);
#pragma aux mc_tree_read_current modify exact [eax ebx ecx edx]
uint32 mc_validate_heap(uint32,uint32);
#pragma aux mc_validate_heap modify exact [eax ebx ecx edx]
void mc_free(uint32);
#pragma aux mc_free modify exact [eax]
int mc_checked_format(char *,const char *,char **);
#pragma aux mc_checked_format modify exact [eax edx ebx]
void __pascal mc_set_heap_handler(mc_heap_callback *);
#pragma aux (__pascal) mc_set_heap_handler modify exact [eax]
char *__pascal mc_basename(const char *);
#pragma aux (__pascal) mc_basename modify exact [eax ebx ecx edx]
void __pascal mc_initialize_allocation(struct mc_allocation *,uint8,uint32,uint32);
#pragma aux (__pascal) mc_initialize_allocation modify exact [eax ebx ecx edx]
void __pascal mc_mark_allocation(struct mc_allocation *);
#pragma aux (__pascal) mc_mark_allocation modify exact [eax ebx ecx edx]
uint32 __pascal mc_uses_guards(uint8);
#pragma aux (__pascal) mc_uses_guards modify exact [eax]
char *__pascal mc_describe_allocation(struct mc_allocation *);
#pragma aux (__pascal) mc_describe_allocation modify exact [eax ebx ecx edx]
char *mc_origin_prefix(void);
#pragma aux mc_origin_prefix modify exact [eax]
int __pascal mc_format_location(char *,const char *,uint32);
#pragma aux (__pascal) mc_format_location modify exact [eax ecx edx]
void __pascal mc_adjust_allocation(struct mc_allocation *);
#pragma aux (__pascal) mc_adjust_allocation modify exact [eax edx ebx]
void __pascal mc_unadjust_allocation(struct mc_allocation *);
#pragma aux (__pascal) mc_unadjust_allocation modify exact [eax edx ebx]
void __pascal mc_write_guard(uint32);
#pragma aux (__pascal) mc_write_guard modify exact [eax ebx ecx edx]
void __pascal mc_write_end_guard(uint32,uint32);
#pragma aux (__pascal) mc_write_end_guard modify exact [eax ebx ecx edx]
uint32 __pascal mc_test_guard(uint32);
#pragma aux (__pascal) mc_test_guard modify exact [eax ebx ecx edx]
uint32 __pascal mc_test_end_guard(uint32,uint32);
#pragma aux (__pascal) mc_test_end_guard modify exact [eax ebx ecx edx]
extern char mc_s_6ce8[];
extern char mc_s_6d20[];
extern char mc_s_6d34[];
extern char mc_s_6d48[];
extern char mc_s_6d4f[];
extern char mc_s_6d57[];
extern char mc_s_6d60[];
extern char mc_s_6d7f[];
extern char mc_s_6d9a[];
extern uint32 mc_error_bits_value;
#pragma aux (__pascal) mc_raise modify exact [eax ecx]
#pragma aux (__pascal) mc_set_heap_mode modify exact [eax ebx ecx edx]
#pragma aux (__pascal) mc_add_allocation modify exact [eax ebx ecx edx]
#pragma aux (__pascal) mc_remove_allocation modify exact [eax ebx ecx edx]
#pragma aux (__pascal) mc_find_record modify exact [eax ebx ecx edx]
#pragma aux (__pascal) mc_record_text modify exact [eax ebx ecx edx]
#pragma aux (__pascal) mc_check_guards modify exact [eax ebx ecx edx]
#pragma aux (__pascal) mc_lookup_allocation modify exact [eax ebx ecx edx]
int mc_format_arguments(char *,const char *,char **);
#pragma aux mc_format_arguments modify exact [eax edx ebx]

uint32 __pascal mc_lookup_allocation(uint32 pointer,uint8 operation,struct mc_allocation *record) {
 struct mc_allocation found;uint32 result=0,search;
 if(!mc_check_access(operation,pointer,mc_allocation_role)) {
  search=mc_uses_guards(operation)?pointer-mc_guard_width:pointer;mc_active_record=&found;
  if(mc_tree_find(search,mc_active_record)) {
   if(mc_search_heap && (!(mc_flags1&128) || !mc_search_heap || mc_validate_heap(pointer,1)==1)) result=2;
   else {
    mc_raise(11);mc_report(mc_msg_invalid_free,mc_context(),pointer);
    if(mc_bad_free_handler) {++mc_callback_depth;if(mc_bad_free_handler(pointer)) mc_diagnostic(mc_s_6d7f);if(mc_bad_free_handler(search)) mc_diagnostic(mc_s_6d9a);--mc_callback_depth;}
   }
  } else {
   mc_copy_far(record,&found,22);if(mc_uses_guards(operation)) mc_check_guards(record,mc_destination_role,operation);result=1;
  }
 }
 return result;
}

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


struct handle_store;
struct tree_key {uint32 key,value;uint16 flags;};
typedef short tree_compare(const void *,const void *);
#pragma aux tree_compare parm [eax] [edx] value [ax] modify exact [eax]
typedef void runtime_callback(void);
#pragma aux runtime_callback modify exact [eax ebx ecx edx]
uint32 mark_handle_store(uint16 *);
#pragma aux mark_handle_store modify exact [eax]
uint16 open_handle_store(struct handle_store **,uint32,uint16,uint16,tree_compare *,uint16);
#pragma aux open_handle_store modify exact [eax ebx ecx edx]
void close_handle_store(struct handle_store *);
#pragma aux close_handle_store modify exact [eax]
uint16 insert_handle_entry(struct handle_store *,struct tree_key *);
#pragma aux insert_handle_entry modify exact [eax ebx ecx edx]
uint16 erase_handle_entry(struct handle_store *,struct tree_key *);
#pragma aux erase_handle_entry modify exact [eax edx]
uint16 lookup_handle_entry(struct handle_store *,struct tree_key *);
#pragma aux lookup_handle_entry modify exact [eax edx]
uint16 update_handle_record(struct handle_store *,struct tree_key *);
#pragma aux update_handle_record modify exact [eax edx]
uint16 position_handle_store(struct handle_store *,short);
#pragma aux position_handle_store modify exact [eax]
uint16 step_handle_store(struct handle_store *,struct tree_key *);
#pragma aux step_handle_store modify exact [eax]
char *mc_get_environment(const char *);
#pragma aux mc_get_environment modify exact [eax]
uint32 mc_heap_is_empty(void);
#pragma aux mc_heap_is_empty modify exact [eax]
uint32 mc_scan_stack(void);
#pragma aux mc_scan_stack modify exact [eax]
uint32 mc_current_stack(void);
#pragma aux mc_current_stack modify exact [eax]
void mc_bootstrap_reset(void);
#pragma aux mc_bootstrap_reset modify exact [eax ebx ecx edx]
void __cdecl mc_parse_options(void *);
uint32 __pascal mc_apply_runtime_setting(uint32);
void __pascal mc_install_exception_handler(uint32);
void mc_fill_stack(void);
#pragma aux mc_fill_stack modify exact [eax ebx ecx edx]
void mc_post_start(void);
#pragma aux mc_post_start modify exact [eax ebx ecx edx]
void __cdecl mc_runtime_label(const char *,...);
void __pascal mc_set_source(const char *,uint32);
uint32 __pascal mc_report_allocations(uint8);
void mc_log_summary(void);
int mc_log_close(void);
void mc_restore_vectors(void);
#pragma aux mc_restore_vectors modify exact [eax ebx ecx edx]
uint32 mc_raw_size(uint32);
#pragma aux mc_raw_size modify exact [eax]
int mc_file_access(const char *,uint32);
#pragma aux mc_file_access modify exact [eax edx]
#pragma aux (__cdecl) mc_format_text modify exact [eax]
void mc_dispatch_stack_failure(void);
#pragma aux mc_dispatch_stack_failure modify exact [eax ecx edx]
uint32 mc_tree_finish_status(uint16);
#pragma aux mc_tree_finish_status modify exact [eax]
extern uint8 mc_flags2;
extern uint16 mc_near_null_word;
extern uint16 mc_far_null_word;
extern uint8 mc_scan_tick;
extern uint16 mc_scan_frequency;
extern uint16 mc_danger_zone;
extern uint32 mc_stack_minimum;
extern uint32 mc_stack_danger;
extern uint32 mc_stack_bottom;
extern uint32 mc_danger_bytes;
extern runtime_callback * mc_stack_callback;
extern char * mc_environment;
extern uint32 mc_environment_tries;
extern uint32 mc_initial_configuration;
extern uint8 mc_override_autoinit;
extern uint8 mc_override_profile;
extern uint8 mc_override_validation;
extern uint8 mc_code_writes;
extern uint16 mc_override_frequency;
extern uint16 mc_override_danger;
extern uint8 mc_override_logging;
extern uint8 mc_override_trace;
extern uint8 mc_override_flush;
extern uint8 mc_keep_exception_handler;
extern runtime_callback * mc_initialization_callback;
extern runtime_callback * mc_final_callback;
extern uint8 mc_reference_count;
extern uint8 mc_stop_busy;
extern uint8 mc_extra_flags;
extern uint32 mc_exception_handler;
extern uint16 mc_brand_id;
extern const char * mc_initial_file;
extern uint32 mc_initial_line;
extern uint16 mc_tree_pool;
extern struct handle_store * mc_tree_handle;
extern uint32 mc_tree_count_value;
extern int mc_tree_status_value;
extern uint32 mc_tree_record_size;
extern uint32 mc_filename_sequence;
extern struct tree_key mc_tree_key;
extern uint16 mc_near_extent;
extern uint16 mc_far_extent;
extern char mc_brand_label[];
extern char mc_tree_directory[];
extern char *mc_tree_error_strings[];
extern char *mc_near_name;
extern char *mc_far_name;
extern char *mc_msg_null;
extern char *mc_msg_null_pointer;
extern char *mc_msg_brand;
extern char *mc_msg_active;
extern char *mc_msg_disk_warning;
extern char *mc_msg_directory;
extern char mc_s_811c[];
extern char mc_s_8121[];
extern char mc_s_8129[];
extern char mc_s_8134[];
extern char mc_s_8146[];
extern char mc_s_82aa[];
extern char mc_s_82ac[];
extern char mc_s_82b1[];
extern char mc_s_82be[];
void mc_reset_near_null(void);
#pragma aux mc_reset_near_null modify exact []
void mc_reset_far_null(void);
#pragma aux mc_reset_far_null modify exact []
uint32 mc_heap_trace(void);
#pragma aux mc_heap_trace modify exact [eax]
void mc_reset_nulls(void);
#pragma aux mc_reset_nulls modify exact []
uint32 mc_check_nulls(void);
#pragma aux mc_check_nulls modify exact [eax ebx ecx edx]
void mc_signal_stack_failure(void);
#pragma aux mc_signal_stack_failure modify exact [eax ecx edx]
uint32 mc_mark_stack_failure(void);
#pragma aux mc_mark_stack_failure modify exact [eax ecx]
void mc_clear_stack_failure(void);
#pragma aux mc_clear_stack_failure modify exact []
uint32 mc_stack_failed(void);
#pragma aux mc_stack_failed modify exact [eax]
void mc_stack_trace(void);
#pragma aux mc_stack_trace modify exact [eax ebx ecx edx]
runtime_callback *__pascal mc_set_stack_callback(runtime_callback *callback);
#pragma aux (__pascal) mc_set_stack_callback modify exact [eax edx]
runtime_callback *mc_get_stack_callback(void);
#pragma aux mc_get_stack_callback modify exact [eax]
uint32 mc_has_environment(void);
#pragma aux mc_has_environment modify exact [eax]
void mc_initialize_runtime(void);
#pragma aux mc_initialize_runtime modify exact [eax ebx ecx edx]
void __pascal mc_start_runtime(const char *file,uint32 line,uint32 configuration);
#pragma aux (__pascal) mc_start_runtime modify exact [eax ebx ecx edx]
uint32 mc_stop_runtime(void);
#pragma aux mc_stop_runtime modify exact [eax ebx ecx edx]
uint8 __pascal mc_near_pointer_small(uint32 pointer);
#pragma aux (__pascal) mc_near_pointer_small value [al] modify exact [eax]
uint8 __pascal mc_far_pointer_small(uint32 pointer);
#pragma aux (__pascal) mc_far_pointer_small value [al] modify exact [eax]
uint32 __pascal mc_check_access(uint8 operation,uint32 pointer,const char *role);
#pragma aux (__pascal) mc_check_access modify exact [eax ebx ecx edx]
uint32 mc_allocation_size(uint32 pointer);
#pragma aux mc_allocation_size modify exact [eax]
char *__pascal mc_make_tree_filename(const char *prefix);
#pragma aux (__pascal) mc_make_tree_filename modify exact [eax ebx ecx edx]
uint32 __pascal mc_tree_open(uint32 size,uint32 mode,const char *prefix,uint16 pool);
#pragma aux (__pascal) mc_tree_open modify exact [eax ebx ecx edx]
void mc_tree_close(void);
#pragma aux mc_tree_close modify exact [eax]
uint32 __pascal mc_tree_insert(uint32 address,struct mc_allocation *record);
#pragma aux (__pascal) mc_tree_insert modify exact [eax ebx ecx edx]
uint32 __pascal mc_tree_delete(uint32 address);
#pragma aux (__pascal) mc_tree_delete modify exact [eax edx]
uint32 __pascal mc_tree_find(uint32 address,struct mc_allocation *record);
#pragma aux (__pascal) mc_tree_find modify exact [eax edx]
uint32 mc_tree_read_current(void);
#pragma aux mc_tree_read_current modify exact [eax edx]
uint32 mc_tree_first(void);
#pragma aux mc_tree_first modify exact [eax edx]
uint32 __pascal mc_tree_step(struct mc_allocation *record);
#pragma aux (__pascal) mc_tree_step modify exact [eax edx]
uint32 mc_tree_disk_rocket(void);
#pragma aux mc_tree_disk_rocket modify exact [eax]
char *__pascal mc_tree_error_text(uint32 error);
#pragma aux (__pascal) mc_tree_error_text modify exact [eax]
uint32 mc_tree_count(void);
#pragma aux mc_tree_count modify exact [eax]
int mc_tree_status(void);
#pragma aux mc_tree_status modify exact [eax]

void __pascal mc_start_runtime(const char *file,uint32 line,uint32 configuration) {
 uint32 status;if(configuration) mc_apply_runtime_setting(configuration);
 if(++mc_reference_count!=1) return;mc_initialized=1;mc_initialize_runtime();
 if(mc_flags1&8) mc_stack_state|=1;if(mc_scan_frequency) mc_stack_state|=8;
 if(mc_flags0&1) {
  mc_last_operation=0;mc_initial_file=file;mc_file=file;mc_initial_line=line;mc_line=line;++mc_depth;++mc_callback_depth;mc_initialization_callback();--mc_callback_depth;
  if(!mc_brand_id) {mc_report(mc_msg_brand);mc_error_bits_value=(uint32)-1;return;}
  mc_flags0=(mc_flags0&0xe3)|4;if(mc_get_environment(mc_s_8129)) mc_flags2&=~1;
  if((mc_flags2&1) && mc_exception_handler) mc_install_exception_handler(mc_exception_handler);
  if(mc_stack_state&1) mc_fill_stack();if(mc_allocation_callback) mc_allocation_callback(0,0);
  status=mc_tree_open(22,(mc_flags1&2)!=0,mc_tree_directory,mc_tree_pool);
  if(status) {if(status==7) mc_report(mc_msg_directory);else {mc_raise(9);mc_report(mc_msg_tree,mc_context(),mc_s_8134,status);}return;}
  if(mc_tree_disk_rocket() && (mc_flags1&1)) mc_report(mc_msg_disk_warning);
  mc_runtime_label(mc_s_8146);mc_report(mc_msg_active,3,0x50,mc_brand_label);
  mc_enabled=(mc_flags0&1)!=0;mc_reset_far_null();mc_reset_near_null();
  if(mc_suppressed) mc_set_source(file,line);mc_enter(0);mc_leave();--mc_depth;
 } else if(mc_exception_handler && mc_keep_exception_handler) mc_install_exception_handler(mc_exception_handler);
}

/* Restored from the pinned MemCheck support instructions; see docs/RDH.md. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned uint32;
extern uint8 mc_stack_state,mc_flags0,mc_trace_flags,mc_guard_width;
extern uint32 mc_stack_top,mc_stack_bottom,mc_stack_danger,mc_stack_minimum,mc_allocation_sequence;
extern char *mc_operation_names[];
extern char mc_operation_buffer[];
extern const char *mc_msg_nomemory;
uint32 mc_far_length(const char __far *);
#pragma aux mc_far_length parm [eax dx] modify exact [eax ebx ecx edx]
void mc_far_copy_count(char __far *,const char __far *,uint32);
#pragma aux mc_far_copy_count parm routine [eax dx] [ebx cx] modify exact [eax ebx ecx edx]
void mc_refresh_stack_metric(void);
#pragma aux mc_refresh_stack_metric modify exact [eax]
uint32 mc_current_stack(void);
#pragma aux mc_current_stack modify exact [eax]
void __pascal mc_enter(uint8);
#pragma aux (__pascal) mc_enter modify exact [eax ebx ecx edx]
void mc_leave(void);
#pragma aux mc_leave modify exact [eax ebx ecx edx]
uint8 mc_is_active(void);
#pragma aux mc_is_active value [al] modify exact [eax]
uint32 mc_raw_allocate(uint32);
#pragma aux mc_raw_allocate modify exact [eax]
void mc_raw_fill(uint32,uint32,uint32);
#pragma aux mc_raw_fill modify exact [eax edx ebx]
uint32 __pascal mc_add_allocation(uint8,uint32,uint32);
#pragma aux (__pascal) mc_add_allocation modify exact [eax ebx ecx edx]
void __pascal mc_raise(uint32);
#pragma aux (__pascal) mc_raise modify exact [eax ecx]
char *mc_context(void);
#pragma aux mc_context modify exact [eax ebx ecx edx]
void __cdecl mc_report(const char *,...);
#pragma aux (__cdecl) mc_report modify exact [eax ecx edx]
uint32 mc_calloc(uint32 count,uint32 size);
#pragma aux mc_calloc modify exact [eax edx]

uint32 mc_calloc(uint32 count,uint32 size) {
 uint8 operation,active,failed;uint32 result=0,bytes=count*size,total=bytes;
 failed=0;active=0;if(mc_trace_flags&32) operation=0x24;else operation=0xe;
 mc_enter(operation);
 if(mc_is_active()) {total=bytes+2*mc_guard_width;++mc_allocation_sequence;if(total>(uint32)-33) failed=1;active=1;}
 if(!failed) {result=mc_raw_allocate(total);if(result) mc_raw_fill(result,0,total);else failed=1;}
 if(active==1) {
  if(!failed && mc_add_allocation(operation,result,total)) failed=1;
  if(!failed) result+=mc_guard_width;
  else {mc_raise(13);mc_report(mc_msg_nomemory,mc_context(),bytes,mc_allocation_sequence);result=0;}
 }
 mc_leave();return result;
}

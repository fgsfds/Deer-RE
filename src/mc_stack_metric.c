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
uint32 __pascal mc_stack_metric(uint32 metric);
#pragma aux (__pascal) mc_stack_metric modify exact [eax edx]

uint32 __pascal mc_stack_metric(uint32 metric) {
 uint32 disabled;
 if(!(mc_stack_state&1)) return 0;
 disabled=(mc_flags0&1)==0;if(disabled) return 0;
 mc_refresh_stack_metric();
 switch(metric) {
 case 0: return mc_stack_top-mc_stack_bottom;
 case 1: return mc_stack_top-mc_stack_danger;
 case 2: return mc_current_stack()<mc_stack_top?mc_stack_top-mc_current_stack():0;
 case 3: return mc_stack_top-mc_stack_minimum;
 case 4: return mc_stack_top-mc_stack_danger>(mc_current_stack()<mc_stack_top?mc_stack_top-mc_current_stack():0)?mc_stack_top-mc_stack_danger-(mc_current_stack()<mc_stack_top?mc_stack_top-mc_current_stack():0):0;
 case 5: return mc_stack_minimum>mc_stack_bottom?mc_stack_minimum-mc_stack_bottom:0;
 case 6: default: return 0;
 }
}

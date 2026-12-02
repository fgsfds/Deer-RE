/* Restored from the pinned MemCheck allocation compatibility wrappers; see docs/RDH.md. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned uint32;
struct mc_allocation {uint32 address;uint16 flags;uint32 tag,size;const char *file;uint32 line;};
typedef char allocation_size_check[sizeof(struct mc_allocation)==22?1:-1];
extern uint8 mc_trace_flags,mc_guard_width;
extern uint32 mc_allocation_sequence;
extern const char *mc_msg_nomemory;
void __pascal mc_enter(uint8);
#pragma aux (__pascal) mc_enter modify exact [eax ebx ecx edx]
void mc_leave(void);
#pragma aux mc_leave modify exact [eax ebx ecx edx]
uint8 mc_is_active(void);
#pragma aux mc_is_active value [al] modify exact [eax]
uint32 mc_raw_allocate(uint32);
#pragma aux mc_raw_allocate modify exact [eax]
void mc_raw_free(uint32);
#pragma aux mc_raw_free modify exact [eax]
uint32 mc_raw_compat_realloc(uint32,uint32);
#pragma aux mc_raw_compat_realloc modify exact [eax edx]
uint32 __pascal mc_add_allocation(uint8,uint32,uint32);
#pragma aux (__pascal) mc_add_allocation modify exact [eax ebx ecx edx]
uint32 __pascal mc_remove_allocation(struct mc_allocation *);
#pragma aux (__pascal) mc_remove_allocation modify exact [eax ebx ecx edx]
uint32 __pascal mc_lookup_allocation(uint32,uint8,struct mc_allocation *);
#pragma aux (__pascal) mc_lookup_allocation modify exact [eax ebx ecx edx]
void __pascal mc_raise(uint32);
#pragma aux (__pascal) mc_raise modify exact [eax ecx]
char *mc_context(void);
#pragma aux mc_context modify exact [eax ebx ecx edx]
void __cdecl mc_report(const char *,...);
#pragma aux (__cdecl) mc_report modify exact [eax ecx edx]
uint32 __pascal mc_pascal_allocate(uint32);
#pragma aux (__pascal) mc_pascal_allocate modify exact [eax ebx ecx edx]
void __pascal mc_pascal_free(uint32);
#pragma aux (__pascal) mc_pascal_free modify exact [eax ebx ecx edx]
uint32 __pascal mc_pascal_allocate(uint32 size);
#pragma aux (__pascal) mc_pascal_allocate modify exact [eax ebx ecx edx]

uint32 __pascal mc_pascal_allocate(uint32 size) {
 uint32 result=0,raw=0,total,operation=(uint8)((mc_trace_flags&32)?0x24:0x4d);uint8 failed=0;
 mc_enter(operation);
 if(!mc_is_active()) result=mc_raw_allocate(size);
 else {
  total=size+2*mc_guard_width;++mc_allocation_sequence;
  if(total>(uint32)-33) failed=1;
  else {raw=mc_raw_allocate(total);if(!raw || mc_add_allocation(operation,raw,total)) failed=1;else result=raw+mc_guard_width;}
  if(failed) {mc_raise(13);mc_report(mc_msg_nomemory,mc_context(),size,mc_allocation_sequence);if(raw) mc_raw_free(raw);result=0;}
 }
 mc_leave();return result;
}

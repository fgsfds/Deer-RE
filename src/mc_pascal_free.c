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
void __pascal mc_pascal_free(volatile uint32 pointer);
#pragma aux (__pascal) mc_pascal_free modify exact [eax ebx ecx edx]

void __pascal mc_pascal_free(volatile uint32 pointer) {
 struct mc_allocation record;uint32 kind=1;uint8 operation;
 if(mc_trace_flags&64) operation=0x1c;else operation=0x4c;
 mc_enter(operation);
 if(mc_is_active()) {
  if(!pointer) kind=0;else kind=mc_lookup_allocation(pointer,operation,&record);
  if(kind==1) {mc_remove_allocation(&record);pointer-=mc_guard_width;}else if(kind==2) kind=1;
 }
 if(kind==1) mc_raw_free(pointer);mc_leave();
}

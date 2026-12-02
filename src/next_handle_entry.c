/* Restored from the original runtime handle-store instructions; see docs/RDH.md. */
typedef unsigned uint32;
typedef unsigned short uint16;
struct handle_node {uint32 id;short count;uint16 flags;uint32 left;uint32 data[60];};
struct handle_path {uint32 id;short slot;};
typedef short compare_function(const void *,const void *);
#pragma aux compare_function parm [eax] [edx] value [ax] modify exact [eax]
struct handle_store {
 uint32 key,value,child;short status;uint16 flags;short spare10,depth;
 struct handle_path path[8];compare_function *compare;uint32 free_node,next_node;
 struct handle_node *root,*current;uint32 spare58;void *reserve_node,*node_blocks;
 uint32 operations,generation;short max_depth;char spare6e[6];short spare74;uint16 flags76;
 void *record_free;uint32 record_origin,spare80;void *record_blocks,*record_reserve,*record_low,*record_high;
 uint32 spare94;uint16 record_size,records_per_block;uint32 spare9c;short sparea0;uint16 flagsa2;char context[136];
};
struct handle_record {uint32 key,value;uint16 flags;};
typedef char store_size_check[sizeof(struct handle_store)==300?1:-1];
typedef char path_size_check[sizeof(struct handle_path)==6?1:-1];
typedef char node_size_check[sizeof(struct handle_node)==252?1:-1];
extern struct handle_store *active_handle;
void *allocate_handle_memory(uint16);
#pragma aux allocate_handle_memory modify exact [eax]
void release_handle_memory(void *);
#pragma aux release_handle_memory modify exact [eax]
short save_handle_context(void *);
#pragma aux save_handle_context modify exact [eax]
void restore_handle_context(void *,int);
#pragma aux restore_handle_context aborts modify exact [eax edx]
short default_handle_compare(const void *,const void *);
#pragma aux default_handle_compare modify exact [eax]
void configure_handle_nodes(uint16);
#pragma aux configure_handle_nodes modify exact [eax]
void configure_handle_records(uint16);
#pragma aux configure_handle_records modify exact [eax]
void release_handle_records(void);
#pragma aux release_handle_records modify exact [eax]
void release_handle_nodes(void);
#pragma aux release_handle_nodes modify exact [eax]
struct handle_node *fetch_handle_node(short,uint32);
#pragma aux fetch_handle_node modify exact [eax edx]
uint16 create_handle_store(uint32,uint16,uint16,compare_function *,uint16);
#pragma aux create_handle_store modify exact [eax edx]
void destroy_handle_store(void);
#pragma aux destroy_handle_store modify exact [eax]
uint16 next_handle_entry(void);
#pragma aux next_handle_entry modify exact [eax]
uint16 previous_handle_entry(void);
#pragma aux previous_handle_entry modify exact [eax]
void first_handle_entry(void);
#pragma aux first_handle_entry modify exact [eax]
void last_handle_entry(void);
#pragma aux last_handle_entry modify exact [eax]
short find_handle_entry(struct handle_record *);
#pragma aux find_handle_entry modify exact [eax]
uint32 store_handle_record(uint32);
#pragma aux store_handle_record modify exact [eax]
void copy_handle_record(uint32,uint32);
#pragma aux copy_handle_record modify exact [eax]
short insert_handle_node(void);
#pragma aux insert_handle_node modify exact [eax]

uint16 next_handle_entry(void) {
 short depth=active_handle->depth,slot;int width;struct handle_node *node=active_handle->current;
 if(active_handle->status==8 || !node) {end:last_handle_entry();return 1;}
 width=3;slot=active_handle->path[depth].slot;
 descend:
 if(depth<active_handle->max_depth) {
  node=fetch_handle_node(++depth,node->data[slot+2]);if(node->flags&4) width=2;
  slot=-width;active_handle->path[depth].slot=slot;goto descend;
 }
 slot+=2;
 climb:
 active_handle->path[depth].slot=slot;
 if(slot==node->count) {
  if(!depth) goto end;
  --depth;node=fetch_handle_node(depth,active_handle->path[depth].id);slot=active_handle->path[depth].slot;
  if(slot<0) slot=0;else if(slot<node->count) slot+=3;
  goto climb;
 }
 active_handle->depth=depth;active_handle->status=0;active_handle->key=node->data[slot];active_handle->value=node->data[slot+1];
 if(!(node->flags&4)) active_handle->child=node->data[slot+2];return 0;

}

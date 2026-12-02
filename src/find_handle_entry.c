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


void handle_record_allocation_error(void *);
#pragma aux handle_record_allocation_error aborts modify exact [eax edx]
void handle_node_allocation_error(struct handle_store *);
#pragma aux handle_node_allocation_error aborts modify exact [eax edx]

struct record_block {
 uint32 spare0;struct record_block *free_next;uint16 free_offset,next_offset,count,sparee;
 char records[2024];struct record_block *previous,*next;
};
struct node_block {
 struct node_block *previous,*next;uint16 count;char reserved[22];struct handle_node nodes[8];
};
typedef char record_block_size_check[sizeof(struct record_block)==2048?1:-1];
typedef char node_block_size_check[sizeof(struct node_block)==2048?1:-1];
#define NODE_OWNER(n) (*(struct node_block **)((char *)(n)+240))
#define FREE_NODE(n) ((struct handle_node *)(n)->left)
void *handle_copy_memory(void *,const void *,uint32);
#pragma aux handle_copy_memory parm [eax] [edx] [ebx] modify exact [eax edx ebx]
void *handle_clear_memory(void *,uint32,uint32);
#pragma aux handle_clear_memory parm [eax] [edx] [ebx] modify exact [eax edx ebx]
struct record_block *allocate_handle_record_block(void);
#pragma aux allocate_handle_record_block modify exact [eax]
void release_handle_record(uint32);
#pragma aux release_handle_record modify exact [eax]
void release_handle_record_block(void);
#pragma aux release_handle_record_block modify exact [eax]
void load_handle_record(void *,uint32);
#pragma aux load_handle_record modify exact [eax edx]
void replace_handle_record(const void *,uint32);
#pragma aux replace_handle_record modify exact [eax edx]
uint16 locate_handle_record(uint32);
#pragma aux locate_handle_record modify exact [eax]
void insert_handle_words(struct handle_node *,short,short);
#pragma aux insert_handle_words modify exact [eax edx ebx]
void remove_handle_words(struct handle_node *,short,short);
#pragma aux remove_handle_words modify exact [eax edx ebx]
struct handle_node *allocate_handle_node(void);
#pragma aux allocate_handle_node modify exact [eax]
void release_handle_node(struct handle_node *);
#pragma aux release_handle_node modify exact [eax]
void release_handle_node_block(void);
#pragma aux release_handle_node_block modify exact [eax]
void allocate_handle_node_block(void);
#pragma aux allocate_handle_node_block modify exact [eax]

short find_handle_entry(struct handle_record *key) {
 struct handle_node *node=active_handle->root;int width=3;short depth,limit,slot,previous,result;
 if(active_handle->status==0 && active_handle->compare(key,active_handle)==0) return 0;
 if(active_handle->status==8) {active_handle->current=node;return 1;}
 if(node->count==0) {active_handle->status=8;active_handle->path[0].slot=-2;active_handle->current=node;return 1;}
 depth=0;active_handle->status=4;
 for(;;) {
  if(node->flags&4) width=2;
  limit=node->count;slot=(short)(((int)limit/(short)width>>1)*(short)width);
  result=active_handle->compare(key,&node->data[slot]);
  if(result==0) previous=slot;
  else {
   if(result<0) {previous=-width;limit=slot;slot=0;} else {previous=slot;slot+=width;}
   while(slot<limit) {
    result=active_handle->compare(key,&node->data[slot]);
    if(result<=0) {if(result==0) previous=slot;break;}
    previous=slot;slot+=width;
   }
  }
  active_handle->path[depth].slot=previous;
  if(result==0) {
   active_handle->status=result;active_handle->key=node->data[previous];active_handle->value=node->data[previous+1];
   if(!(node->flags&4)) active_handle->child=node->data[previous+2];
   break;
  }
  if(node->flags&4) {
   if(previous>=0 && previous<node->count) {active_handle->status=0;active_handle->key=node->data[previous];active_handle->value=node->data[previous+1];}
   break;
  }
  node=fetch_handle_node(++depth,node->data[previous+2]);
 }
 active_handle->depth=depth;active_handle->current=node;return result;
}

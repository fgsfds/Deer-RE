/* Restored from the pinned MemCheck settings/logging instructions; see docs/RDH.md. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned uint32;
extern unsigned char mc_flags0;
extern unsigned char mc_flags1;
extern unsigned char mc_flags2;
extern unsigned short mc_far_extent;
extern unsigned short mc_near_extent;
extern unsigned short mc_danger_zone;
extern unsigned short mc_scan_frequency;
extern unsigned char mc_fill_character;
extern unsigned char mc_code_writes;
extern unsigned char mc_search_heap;
extern char * mc_environment;
extern char * mc_log_filename;
extern void * mc_log_stream;
extern unsigned char mc_log_initialized;
extern int mc_argc;
extern char ** mc_argv;
extern unsigned mc_stack_top;
extern unsigned mc_stack_bottom;
extern unsigned char mc_stack_state;
extern unsigned mc_max_memory;
struct exception_vector {uint8 vector;char reserved[6];};
extern struct exception_vector mc_exception_vectors[];
extern char mc_fallback_stream[];
extern char mc_s_8568[];
extern char mc_s_856b[];
extern char mc_s_8571[];
extern char mc_s_8573[];
extern char mc_s_85a3[];
extern char mc_s_85e4[];
extern char mc_s_85f1[];
extern char mc_s_85ff[];
extern char mc_s_8601[];
extern char mc_s_8603[];
extern char mc_s_8608[];
extern char mc_s_8618[];
extern char mc_s_8630[];
extern char mc_s_8646[];
extern char mc_s_8654[];
extern char mc_s_866f[];
extern char mc_s_8672[];
extern char mc_s_8676[];
extern char mc_s_86a2[];
extern char mc_s_86ce[];
extern char mc_s_86df[];
extern char mc_s_86e3[];
extern char mc_s_86e6[];
extern char mc_s_871a[];
extern char mc_s_872f[];
extern char mc_s_8738[];
extern char mc_s_873b[];
extern char mc_s_873f[];
extern char mc_s_876e[];
extern char mc_s_878f[];
extern char mc_s_87bb[];
extern char mc_s_87cb[];
extern char mc_s_87d2[];
extern char mc_s_87d8[];
extern char mc_s_880a[];
extern char mc_s_880f[];
extern char mc_s_8816[];
extern char mc_s_8834[];
extern char mc_s_8864[];
extern char mc_s_887c[];
extern char mc_s_8891[];
extern char mc_s_8898[];
extern char mc_s_889d[];
extern char mc_s_88e3[];
extern char mc_s_88e7[];
extern char mc_s_88fd[];
extern char mc_s_8908[];
extern char mc_s_8930[];
extern char mc_s_8945[];
extern char mc_s_8960[];
extern char mc_s_8973[];
extern char mc_s_897c[];

int mc_put_string(const char *,void *);
#pragma aux mc_put_string modify exact [eax edx]
void *mc_open_stream(const char *,const char *);
#pragma aux mc_open_stream modify exact [eax edx]
int mc_close_stream(void *);
#pragma aux mc_close_stream modify exact [eax]
int mc_flush_stream(void *);
#pragma aux mc_flush_stream modify exact [eax edx]
int __cdecl mc_format(char *,const char *,...);
int __cdecl mc_print_stream(void *,const char *,...);
int mc_format_arguments(char *,const char *,char **);
#pragma aux mc_format_arguments modify exact [eax edx ebx]
uint32 mc_time(uint32 *);
#pragma aux mc_time modify exact [eax]
char *mc_time_text(uint32 *);
#pragma aux mc_time_text modify exact [eax edx]
char *mc_copy_text(char *,const char *);
#pragma aux mc_copy_text modify exact [eax edx]
char *mc_append_text(char *,const char *);
#pragma aux mc_append_text modify exact [eax edx]
void mc_banner(void);
#pragma aux mc_banner modify exact [eax ebx ecx edx]
uint32 __pascal mc_stack_metric(uint32);
uint32 mc_error_bits(void);
#pragma aux mc_error_bits modify exact [eax]
char *__pascal mc_error_name(uint32);
#pragma aux (__pascal) mc_error_name modify exact [eax]
uint32 mc_log_noop(void);
#pragma aux mc_log_noop modify exact [eax]
void __pascal mc_log_indent(const char *,void *);
#pragma aux (__pascal) mc_log_indent modify exact [eax edx ebx]
void __pascal mc_log_detail(const char *,void *);
#pragma aux (__pascal) mc_log_detail modify exact [eax edx ebx]
void *__pascal mc_log_open(const char *);
#pragma aux (__pascal) mc_log_open modify exact [eax edx]
void mc_log_settings(void);
#pragma aux mc_log_settings modify exact [eax ebx ecx edx]
int mc_log_close(void);
#pragma aux mc_log_close modify exact [eax]
int __cdecl mc_log_printf(const char *,...);
void __pascal mc_log_write(const char *);
int mc_log_flush(void);
#pragma aux mc_log_flush modify exact [eax edx]
uint8 __pascal mc_log_autoflush(uint8);
#pragma aux (__pascal) mc_log_autoflush value [al] modify exact [eax]
void mc_log_summary(void);
#pragma aux mc_log_summary modify exact [eax ebx ecx edx]

void mc_log_summary(void) {
 uint32 errors,mask;int i;
 if(!(mc_flags1&16)) return;
 mc_log_printf(mc_s_88e7);
 if(mc_stack_state&1) mc_log_printf(mc_s_8908,mc_s_88fd,mc_stack_metric(3),mc_stack_metric(3),mc_stack_metric(0),mc_stack_metric(0));
 mc_log_printf(mc_s_8945,mc_s_8930,mc_max_memory,mc_max_memory);
 errors=mc_error_bits();if(mc_error_bits()) {
  mc_log_printf(mc_s_8960);
  for(i=0;i<32;i++) {mask=i?1u<<(i-1):0;if(errors&mask) mc_log_printf(mc_s_8973,mc_error_name(i));}
 }
 mc_log_printf(mc_s_897c);
}

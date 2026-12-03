/* Restored from the original Deer runtime callback. */
extern const char cd_failure_notice[],cd_failure_exit[];
void print_notice(const char *);
#pragma aux print_notice modify exact [eax]
void game_exit(const char *);
#pragma aux game_exit aborts modify exact [eax]
void cd_error_handler(void) {print_notice(cd_failure_notice);game_exit(cd_failure_exit);}

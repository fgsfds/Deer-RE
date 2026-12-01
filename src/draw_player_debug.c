/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct player {char prefix[0x214];int posx,posy,posz,horiz;char gap224[0x70];short ang;char tail[0x38d];};
extern struct player players[16];
extern short myconnectindex,view_player;
extern int debug_vars[5],debug_x,debug_y;
extern char debug_buffer[];
extern const char source_name[];
extern const char debug_format0[],debug_format1[],debug_format2[],debug_format3[],debug_format4[];
void __pascal debug_location(unsigned,unsigned);
#pragma aux (__pascal) debug_location modify exact [eax ebx ecx edx]
int __cdecl sprintf(char *,const char *,...);
#pragma aux (__cdecl) sprintf modify exact [eax ebx ecx edx]
void draw_debug_text(int,int,int,int,const char *,int);
#pragma aux draw_debug_text modify exact [eax ebx ecx edx]
void verify_buffer(char *,int,int,const char *,int,int);
#pragma aux verify_buffer modify exact [eax ebx ecx edx]
/* A 31-byte guard identifies the third display row and preserves its
 * independent argument register-load order; three data operands stay fixed. */
void draw_player_debug(void) {
    debug_vars[0]=players[myconnectindex].posx;
    debug_location((unsigned)source_name,53);
    sprintf(debug_buffer,debug_format0,debug_vars[0]);
    draw_debug_text(debug_x,debug_y+8,31,-21,debug_buffer,1);
    verify_buffer(debug_buffer,0,32,source_name,55,32);
    debug_vars[1]=players[myconnectindex].posy;
    debug_location((unsigned)source_name,58);
    sprintf(debug_buffer,debug_format1,debug_vars[1]);
    draw_debug_text(debug_x,debug_y+16,31,-21,debug_buffer,1);
    verify_buffer(debug_buffer,0,32,source_name,60,32);
    debug_vars[2]=players[myconnectindex].ang;
    debug_location((unsigned)source_name,63);
    sprintf(debug_buffer,debug_format2,debug_vars[2]);
    draw_debug_text(debug_x,debug_y+24,31,-21,debug_buffer,1);
    verify_buffer(debug_buffer,0,32,source_name,65,32);
    debug_location((unsigned)source_name,67);
    sprintf(debug_buffer,debug_format3,debug_vars[3]);
    draw_debug_text(debug_x,debug_y+32,31,-21,debug_buffer,1);
    verify_buffer(debug_buffer,0,32,source_name,69,32);
    debug_vars[4]=players[view_player].horiz;
    debug_location((unsigned)source_name,72);
    sprintf(debug_buffer,debug_format4,debug_vars[4]);
    draw_debug_text(debug_x,debug_y+40,31,-21,debug_buffer,1);
    verify_buffer(debug_buffer,0,32,source_name,74,32);
}

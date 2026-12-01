/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern int screen_width,screen_height;
void rotate_sprite(int,int,int,int,int,int,int,int,int,int,int,int);
#pragma aux rotate_sprite modify exact [eax ebx ecx edx]
/* Draw the menu backdrop at the original full-screen bounds. */
void draw_menu_background(void) {rotate_sprite(160<<16,100<<16,65536,0,7040,0,0,74,0,0,screen_width-1,screen_height-1);}

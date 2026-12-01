/*
 * Adapted from NBlood/Redneck-Rampage-RE game6.c/game7.c, startup helpers.
 * Copyright (C) 1996, 2003 - 3D Realms Entertainment
 * Copyright (C) 2017-2019 Nuke.YKT
 * Original source: 1996 - Todd Replogle.
 * Prepared for public release: 03/21/2003 - Charlie Wiederhold, 3D Realms.
 *
 * This file is free software under the GNU General Public License,
 * version 2 or (at your option) any later version.
 * Distributed without any warranty, including MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See GPL-2.0.TXT for the license.
 *
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game7.c
 */
extern const char source_name[],write_defaults_text[];
extern char load_from_group;
extern char *my_mem_buf,*label;
extern int *label_code;
extern char hit_states[],sectors[],sprites[],con_filename[];
void load_defs(char *,char *);
#pragma aux load_defs modify exact [eax]
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax]
int __cdecl printf(const char *,...);
#pragma aux (__cdecl) printf modify exact [eax]
void init_game_pointers(void);
#pragma aux init_game_pointers modify exact [eax]
void init_game_pointers(void) {
 my_mem_buf=hit_states;label_code=(int *)sectors;label=sprites;
 load_defs(con_filename,my_mem_buf);
 if(load_from_group) {
  debug_line((unsigned)source_name,111);printf(write_defaults_text);
  load_defs(con_filename,my_mem_buf);
 }
}

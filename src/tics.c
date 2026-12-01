/*
 * Adapted from NBlood/Redneck-Rampage-RE game2.c, helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game2.c
 */
extern volatile long totalclock;
extern long frame_values[16],frame_count,window_x1,window_y1;
extern const char game_source_name[],tics_format[];
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
int __cdecl format_text(char *,const char *,...);
#pragma aux (__cdecl) format_text modify exact [eax ebx ecx edx]
void print_text(long,long,short,short,char *,char);
#pragma aux print_text parm routine [eax] [edx] [ebx] [ecx] modify exact [eax ebx ecx edx]
void tics(void)
{
    long i;char buffer[10];
    i=totalclock;
    if(i!=frame_values[frame_count]) {
        debug_line((unsigned)game_source_name,0x11c);
        format_text(buffer,tics_format,1920/(i-frame_values[frame_count]));
        print_text(window_x1,window_y1,31,-21,buffer,1);
        frame_values[frame_count]=i;
    }
    frame_count=(frame_count+1)&15;
}

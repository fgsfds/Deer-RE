/*
 * Restored from the original Deer menu-state initialization instructions.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/menus1.c
 */
extern int menu_state_99a0,menu_state_99a4,menu_state_99a8,menu_state_99ac,menu_state_99b4,menu_state_99b8;
extern short menu_state_99b2,menu_state_99b0;
int zero_dx(int);
#pragma aux zero_dx = parm nomemory [edx] value [edx] modify exact [edx];
int zero_cx(int);
#pragma aux zero_cx = parm nomemory [ecx] value [ecx] modify exact [ecx];
short zero_bx(short);
#pragma aux zero_bx = parm nomemory [bx] value [bx] modify exact [ebx];
int zero_di(int);
#pragma aux zero_di = parm nomemory [edi] value [edi] modify exact [edi];
/* Zero-byte register identities retain the original independent clear values. */
void reset_menu_state(void) {
    int a,b,d;
    short c;
    a=zero_dx(0);
    b=zero_cx(0);
    c=zero_bx(0);
    d=zero_di(0);
    menu_state_99a0=a;
    menu_state_99a4=a;
    menu_state_99a8=a;
    menu_state_99ac=a;
    menu_state_99b2=c;
    menu_state_99b4=d;
    menu_state_99b8=b;
    menu_state_99b0=zero_dx(0);
}

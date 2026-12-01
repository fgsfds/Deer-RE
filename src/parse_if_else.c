/*
 * Adapted from NBlood/Redneck-Rampage-RE gamedef2.c, actor movement.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/gamedef2.c
 */
extern int *instruction_pointer;
char parse(void);
#pragma aux parse modify exact [eax]
void parse_if_else(int condition) {
    if(condition) {
        instruction_pointer+=2;
        parse();
    }
    else {
        instruction_pointer=(int *)instruction_pointer[1];
        if(*instruction_pointer==10) {
            instruction_pointer+=2;
            parse();
        }
    }
}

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
extern int fta_on,m_respawn_items,m_respawn_monsters,m_respawn_inventory,player_skill,m_player_skill;
extern char god,warp_on,cashman;
void set_game_defaults(int argc,char **argv) {
 fta_on=1;god=0;m_respawn_items=0;m_respawn_monsters=0;m_respawn_inventory=0;
 warp_on=0;cashman=0;m_player_skill=player_skill=1;
}

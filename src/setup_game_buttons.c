/*
 * Adapted from NBlood/Redneck-Rampage-RE game9.c, simulation and control helpers.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/game9.c
 */
enum game_action {
 gamefunc_Move_Forward,
 gamefunc_Move_Backward,
 gamefunc_Turn_Left,
 gamefunc_Turn_Right,
 gamefunc_Strafe,
 gamefunc_Fire,
 gamefunc_Open,
 gamefunc_Run,
 gamefunc_AutoRun,
 gamefunc_Jump,
 gamefunc_Crouch,
 gamefunc_Look_Up,
 gamefunc_Look_Down,
 gamefunc_Look_Left,
 gamefunc_Look_Right,
 gamefunc_Strafe_Left,
 gamefunc_Strafe_Right,
 gamefunc_Aim_Up,
 gamefunc_Aim_Down,
 gamefunc_Weapon_1,
 gamefunc_Weapon_2,
 gamefunc_Weapon_3,
 gamefunc_Weapon_4,
 gamefunc_Weapon_5,
 gamefunc_Weapon_6,
 gamefunc_Weapon_7,
 gamefunc_Weapon_8,
 gamefunc_Weapon_9,
 gamefunc_Weapon_10,
 gamefunc_Inventory,
 gamefunc_Inventory_Left,
 gamefunc_Inventory_Right,
 gamefunc_Holo_Duke,
 gamefunc_Jetpack,
 gamefunc_NightVision,
 gamefunc_MedKit,
 gamefunc_TurnAround,
 gamefunc_SendMessage,
 gamefunc_Map,
 gamefunc_Shrink_Screen,
 gamefunc_Enlarge_Screen,
 gamefunc_Center_View,
 gamefunc_Holster_Weapon,
 gamefunc_Show_Opponents_Weapon,
 gamefunc_Map_Follow_Mode,
 gamefunc_See_Coop_View,
 gamefunc_Mouse_Aiming,
 gamefunc_Toggle_Crosshair,
 gamefunc_Steroids,
 gamefunc_Quick_Kick,
 gamefunc_Next_Weapon,
 gamefunc_Previous_Weapon
};
void define_control_flag(int,int);
#pragma aux define_control_flag modify exact [eax edx]
void setup_game_buttons(void) {
 define_control_flag(gamefunc_Move_Forward,0);
 define_control_flag(gamefunc_Move_Backward,0);
 define_control_flag(gamefunc_Turn_Left,0);
 define_control_flag(gamefunc_Turn_Right,0);
 define_control_flag(gamefunc_Strafe,0);
 define_control_flag(gamefunc_Fire,0);
 define_control_flag(gamefunc_Open,0);
 define_control_flag(gamefunc_Run,0);
 define_control_flag(gamefunc_AutoRun,0);
 define_control_flag(gamefunc_Jump,0);
 define_control_flag(gamefunc_Crouch,0);
 define_control_flag(gamefunc_Look_Up,0);
 define_control_flag(gamefunc_Look_Down,0);
 define_control_flag(gamefunc_Look_Left,0);
 define_control_flag(gamefunc_Look_Right,0);
 define_control_flag(gamefunc_Strafe_Left,0);
 define_control_flag(gamefunc_Strafe_Right,0);
 define_control_flag(gamefunc_Aim_Up,0);
 define_control_flag(gamefunc_Aim_Down,0);
 define_control_flag(gamefunc_Weapon_1,0);
 define_control_flag(gamefunc_Weapon_2,0);
 define_control_flag(gamefunc_Weapon_3,0);
 define_control_flag(gamefunc_Weapon_4,0);
 define_control_flag(gamefunc_Weapon_5,0);
 define_control_flag(gamefunc_Weapon_6,0);
 define_control_flag(gamefunc_Weapon_7,0);
 define_control_flag(gamefunc_Weapon_8,0);
 define_control_flag(gamefunc_Weapon_9,0);
 define_control_flag(gamefunc_Weapon_10,0);
 define_control_flag(gamefunc_Inventory,0);
 define_control_flag(gamefunc_Inventory_Left,0);
 define_control_flag(gamefunc_Inventory_Right,0);
 define_control_flag(gamefunc_Holo_Duke,0);
 define_control_flag(gamefunc_Jetpack,0);
 define_control_flag(gamefunc_NightVision,0);
 define_control_flag(gamefunc_MedKit,0);
 define_control_flag(gamefunc_TurnAround,0);
 define_control_flag(gamefunc_SendMessage,0);
 define_control_flag(gamefunc_Map,0);
 define_control_flag(gamefunc_Shrink_Screen,0);
 define_control_flag(gamefunc_Enlarge_Screen,0);
 define_control_flag(gamefunc_Center_View,0);
 define_control_flag(gamefunc_Holster_Weapon,0);
 define_control_flag(gamefunc_Show_Opponents_Weapon,0);
 define_control_flag(gamefunc_Map_Follow_Mode,0);
 define_control_flag(gamefunc_See_Coop_View,0);
 define_control_flag(gamefunc_Mouse_Aiming,0);
 define_control_flag(gamefunc_Toggle_Crosshair,0);
 define_control_flag(gamefunc_Steroids,0);
 define_control_flag(gamefunc_Quick_Kick,0);
 define_control_flag(gamefunc_Next_Weapon,0);
 define_control_flag(gamefunc_Previous_Weapon,0);
}

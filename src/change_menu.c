/* Adapted from NBlood/Redneck-Rampage-RE menus1.c cmenu; GPL-2.0-or-later.
 * Copyright (C) 1996, 2003 3D Realms Entertainment; (C) 2017-2019 Nuke.YKT.
 * See GPL-2.0.TXT. */
extern int current_menu;
extern short probey,lastprobey,last_zero,last_fifty,last_threehundred;
void change_menu(short cm)
{
 current_menu=cm;
 if(cm>=1000 && cm<=1009)return;
 if(cm==0)probey=last_zero;
 else if(cm==50)probey=last_fifty;
 else if(cm>=300 && cm<400)probey=last_threehundred;
 else if(cm==110)probey=0;
 else probey=0;
 lastprobey=-1;
}

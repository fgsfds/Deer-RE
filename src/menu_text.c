/*
 * Adapted from NBlood/Redneck-Rampage-RE menus1.c, menu helpers.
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
extern short tile_width[9216];
extern int screen_width,screen_height;
int to_upper(int);
#pragma aux to_upper modify exact [eax]
void rotate_sprite(int,int,int,short,short,int,int,unsigned char,int,int,int,int);
#pragma aux rotate_sprite modify exact [eax ebx ecx edx]
/* Palette and shade are promoted from the original signed-short parameters. */
int menu_text(int x,int y,short s,short p,char *t)
{
    short i, ac, centre;

    y -= 12;

    i = centre = 0;

    if( x == (320>>1) )
    {
        while( *(t+i) )
        {
            if(*(t+i) == ' ')
            {
                centre += 5;
                i++;
                continue;
            }
            ac = 0;
            if(*(t+i) >= '0' && *(t+i) <= '9')
                ac = *(t+i) - '0' + 632-10;
            else if(*(t+i) >= 'a' && *(t+i) <= 'z')
                ac = to_upper(*(t+i)) - 'A' + 632;
            else if(*(t+i) >= 'A' && *(t+i) <= 'Z')
                ac = *(t+i) - 'A' + 632;
            else switch(*(t+i))
            {
                case '.':
                    ac = 694;
                    break;
                case '\'':
                    ac = 714;
                    break;
                case ',':
                    ac = 695;
                    break;
                case '!':
                    ac = 696;
                    break;
                case '?':
                    ac = 697;
                    break;
                case ';':
                    ac = 698;
                    break;
                case ':':
                    ac = 698;
                    break;
                default:
                    centre += 5;
                    i++;
                    continue;
            }

            centre += (tile_width[ac]-1)/2;
            i++;
        }
    }

    if(centre)
        x = (320-centre-10)>>1;

    while(*t)
    {
        if(*t == ' ') {x+=5;t++;continue;}
        ac = 0;
        if(*t >= '0' && *t <= '9')
            ac = *t - '0' + 632-10;
        else if(*t >= 'a' && *t <= 'z')
            ac = to_upper(*t) - 'A' + 632;
        else if(*t >= 'A' && *t <= 'Z')
            ac = *t - 'A' + 632;
        else switch(*t)
        {
            case '.':
                ac = 694;
                break;
            case ',':
                ac = 695;
                break;
            case '!':
                ac = 696;
                break;
            case '\'':
                ac = 714;
                break;
            case '?':
                ac = 697;
                break;
            case ';':
                ac = 698;
                break;
            case ':':
                ac = 699;
                break;
            default:
                x += 5;
                t++;
                continue;
        }

        rotate_sprite(x<<16,y<<16,26214L,0,ac,s,p,10+16,0,0,screen_width-1,screen_height-1);

        x += tile_width[ac]/2;
        t++;
    }
    return (x);
}


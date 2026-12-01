/*
 * Adapted from NBlood/Redneck-Rampage-RE gamedef1.c, vertical movement and script tokenization.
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
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/gamedef1.c
 */

#define NUMKEYWORDS 147
#define NUMOFFIRSTTIMEACTIVE 192
#define NUM_SOUNDS 500
#define RA13_WEAPON 13
#define RA14_WEAPON 14
#define RA16_WEAPON 16
extern unsigned char error,warning,loadfromgrouponly,checking_ifelse;
extern short line_number,total_lines,num_squigilly_brackets;
extern int labelcnt,*scriptptr,*labelcode,*parsing_actor,parsing_state,last_used_size;
extern char *textptr,*label,*last_used_text;
extern const char *keyw[147];
extern char tempbuf[2048],betaname[],music_fn[4][11][13],env_music_fn[11][13];
extern char volume_names[5][33],skill_names[5][33],level_names[35][33],level_file_names[35][128];
extern int partime[35],designertime[35];
extern char fta_quotes[192][64],sounds[500][14];
extern short soundps[500],soundpe[500],soundvo[500];
extern unsigned char soundpr[500],soundm[500],actortype[4096];
extern int *actorscrptr[4096];
extern int impact_damage,max_player_health,max_armour_amount,respawnactortime,respawnitemtime,rdnkfriction,gc;
extern int rpgblastradius,pipebombblastradius,shrinkerblastradius,powderkegblastradius,morterblastradius,bouncemineblastradius,seenineblastradius;
extern int max_ammo_amount[17],numfreezebounces;
extern unsigned char camerashitable,freezerhurtowner,lasermode;
extern short spriteqamount;
extern const char source_name[];
struct user_defs
{
    char god,warp_on,cashman,eog,showallmap;
    char show_help,scrollmode,clipping;
    char user_name[16][32];
    char user_pals[16];
    char ridecule[10][40];
    char savegame[10][22];
    char pwlockout[128],rtsname[128];
    char overhead_on,last_overhead,showweapons;

    short pause_on,from_bonus;
    short camerasprite,last_camsprite;
    short last_level,secretlevel;

    long const_visibility,uw_framerate;
    long camera_time,folfvel,folavel,folx,foly,fola;
    long reccnt;

    int entered_name,screen_tilting,shadows,fta_on,executions,auto_run;
    int coords,tickrate,m_coop,coop,screen_size,lockout,crosshair;
    int wchoice[16][17],playerai;

    int respawn_monsters,respawn_items,respawn_inventory,recstat,monsters_off,brightness;
    int m_respawn_items,m_respawn_monsters,m_respawn_inventory,m_recstat,m_monsters_off,detail;
    int m_ffire,ffire,m_player_skill,m_level_number,m_volume_number,multimode;
    int player_skill,level_number,volume_number,m_marker,marker,mouseflip;

};
extern struct user_defs ud;
unsigned char transword(void);
#pragma aux transword modify exact [eax]
void transnum(void);
#pragma aux transnum modify exact [eax]
void getlabel(void);
#pragma aux getlabel modify exact [eax]
int keyword(void);
#pragma aux keyword modify exact [eax]
int strcmp(const char *,const char *);
#pragma aux strcmp modify exact [eax]
int toupper(int);
#pragma aux toupper modify exact [eax]
int puts(const char *);
#pragma aux puts modify exact [eax]
int kopen4load(const char *,int);
#pragma aux kopen4load modify exact [eax]
int kfilelength(int);
#pragma aux kfilelength modify exact [eax]
int kread(int,void *,int);
#pragma aux kread modify exact [eax ebx edx]
void kclose(int);
#pragma aux kclose modify exact [eax]
char parsecommand(void);
#pragma aux parsecommand modify exact [eax]
unsigned char isaltok(unsigned char);
#pragma aux isaltok parm [eax] value [al] modify exact [eax]
void __pascal debug_line(unsigned,unsigned);
#pragma aux (__pascal) debug_line modify exact [eax ebx ecx edx]
int __cdecl printf(const char *,...);
/* The 0x5ac04 wrapper preserves EBX/EDX; its 0x62aa0 callee preserves
 * ECX/ESI/EDI/EBP. Only EAX changes across this cdecl wrapper. */
#pragma aux (__cdecl) printf modify exact [eax]
extern const char text_1fd8[];
extern const char text_2004[];
extern const char text_2034[];
extern const char text_205c[];
extern const char text_208c[];
extern const char text_20c8[];
extern const char text_2104[];
extern const char text_2134[];
extern const char text_216c[];
extern const char text_219c[];
extern const char text_21d0[];
extern const char text_21f8[];
extern const char text_220c[];
extern const char text_223c[];
extern const char text_226c[];
extern const char text_229c[];
extern const char text_22d0[];
extern const char text_2300[];
extern const char text_2330[];
extern const char text_2364[];
extern const char text_2398[];
extern const char text_23d0[];
extern const char text_23fc[];
extern const char text_2440[];
extern const char text_2484[];
extern const char text_24cc[];
extern const char text_2510[];
extern const char text_2550[];
extern const char text_258c[];
extern const char text_25bc[];
extern const char text_2600[];
extern const char text_263c[];
/* Deer command parser: 147 keywords, include/state/actor definitions,
 * conditional fixups, metadata declarations and 34 startup settings.
 * The two compiler dispatch tables occupy the preceding 728 bytes.
 * Guards retain only the startup-setting register permutation.
 */
char parsecommand(void)
{
    long i, j, k, *tempscrptr;
    char done, *origtptr, temp_ifelse_check, tw;
    short temp_line_number;
    int fp;

    if( error > 12 || ( *textptr == '\0' ) || ( *(textptr+1) == '\0' ) ) return 1;

    tw = transword();

    switch(tw)
    {
        default:
        case -1:
            return 0; //End
        case 39:      //Rem endrem
            scriptptr--;
            j = line_number;
            do
            {
                textptr++;
                if(*textptr == 0x0a) line_number++;
                if( *textptr == 0 )
                {
                    debug_line((unsigned)source_name,0x1e6);printf(text_1fd8,j,label+(labelcnt<<6));
                    error++;
                    return 0;
                }
            }
            while( *textptr != '*' || *(textptr+1) != '/' );
            textptr+=2;
            return 0;
        case 17:
            if( parsing_actor == 0 && parsing_state == 0 )
            {
                getlabel();
                scriptptr--;
                labelcode[labelcnt] = (long) scriptptr;
                labelcnt++;

                parsing_state = 1;

                return 0;
            }

            getlabel();

            for(i=0;i<NUMKEYWORDS;i++)
                if( strcmp( label+(labelcnt<<6),keyw[i]) == 0 )
                {
                    error++;
                    debug_line((unsigned)source_name,0x201);printf(text_2004,line_number,label+(labelcnt<<6));
                    return 0;
                }

            for(j=0;j<labelcnt;j++)
            {
                if( strcmp(label+(j<<6),label+(labelcnt<<6)) == 0 )
                {
                    *scriptptr = labelcode[j];
                    break;
                }
            }

            if(j==labelcnt)
            {
                debug_line((unsigned)source_name,0x210);printf(text_2034,line_number,label+(labelcnt<<6));
                error++;
            }
            scriptptr++;
            return 0;

        case 15:
        case 92:
        case 87:
        case 89:
        case 93:
            transnum();
            return 0;

        case 18:
            if( parsing_state == 0 )
            {
                debug_line((unsigned)source_name,0x221);printf(text_205c,line_number);
                error++;
            }
//            else
            {
                if( num_squigilly_brackets > 0 )
                {
                    debug_line((unsigned)source_name,0x228);printf(text_208c,line_number);
                    error++;
                }
                if( num_squigilly_brackets < 0 )
                {
                    debug_line((unsigned)source_name,0x22d);printf(text_20c8,line_number);
                    error++;
                }
                parsing_state = 0;
            }
            return 0;
        case 19:
            getlabel();
            // Check to see it's already defined

            for(i=0;i<NUMKEYWORDS;i++)
                if( strcmp( label+(labelcnt<<6),keyw[i]) == 0 )
                {
                    error++;
                    debug_line((unsigned)source_name,0x23b);printf(text_2104,line_number,label+(labelcnt<<6));
                    return 0;
                }

            for(i=0;i<labelcnt;i++)
            {
                if( strcmp(label+(labelcnt<<6),label+(i<<6)) == 0 )
                {
                    warning++;
                    debug_line((unsigned)source_name,0x244);printf(text_2134,line_number,label+(labelcnt<<6));
                    break;
                }
            }

            transnum();
            if(i == labelcnt)
                labelcode[labelcnt++] = *(scriptptr-1);
            scriptptr -= 2;
            return 0;
        case 14:

            for(j = 0;j < 4;j++)
            {
                if( keyword() == -1 )
                    transnum();
                else break;
            }

            while(j < 4)
            {
                *scriptptr = 0;
                scriptptr++;
                j++;
            }
            return 0;

        case 32:
            if( parsing_actor || parsing_state )
            {
                transnum();

                j = 0;
                while(keyword() == -1)
                {
                    transnum();
                    scriptptr--;
                    j |= *scriptptr;
                }
                *scriptptr = j;
                scriptptr++;
            }
            else
            {
                scriptptr--;
                getlabel();
                // Check to see it's already defined

                for(i=0;i<NUMKEYWORDS;i++)
                    if( strcmp( label+(labelcnt<<6),keyw[i]) == 0 )
                {
                    error++;
                    debug_line((unsigned)source_name,0x278);printf(text_216c,line_number,label+(labelcnt<<6));
                    return 0;
                }

                for(i=0;i<labelcnt;i++)
                    if( strcmp(label+(labelcnt<<6),label+(i<<6)) == 0 )
                    {
                        warning++;
                        debug_line((unsigned)source_name,0x280);printf(text_219c,line_number,label+(labelcnt<<6));
                        break;
                    }
                if(i == labelcnt)
                    labelcode[labelcnt++] = (long) scriptptr;
                for(j=0;j<2;j++)
                {
                    if(keyword() >= 0) break;
                    transnum();
                }
                for(k=j;k<2;k++)
                {
                    *scriptptr = 0;
                    scriptptr++;
                }
            }
            return 0;

        case 54:
            {
                scriptptr--;
                transnum(); // Volume Number (0/4)
                scriptptr--;

                k = *scriptptr-1;

                if(k >= 0) // if it's background music
                {
                    i = 0;
                    while(keyword() == -1)
                    {
                        while( isaltok(*textptr) == 0 )
                        {
                            if(*textptr == 0x0a) line_number++;
                            textptr++;
                            if( *textptr == 0 ) break;
                        }
                        j = 0;
                        while( isaltok(*(textptr+j)) )
                        {
                            music_fn[k][i][j] = textptr[j];
                            j++;
                        }
                        music_fn[k][i][j] = '\0';
                        textptr += j;
                        if(i > 9) break;
                        i++;
                    }
                }
                else
                {
                    i = 0;
                    while(keyword() == -1)
                    {
                        while( isaltok(*textptr) == 0 )
                        {
                            if(*textptr == 0x0a) line_number++;
                            textptr++;
                            if( *textptr == 0 ) break;
                        }
                        j = 0;
                        while( isaltok(*(textptr+j)) )
                        {
                            env_music_fn[i][j] = textptr[j];
                            j++;
                        }
                        env_music_fn[i][j] = '\0';

                        textptr += j;
                        if(i > 9) break;
                        i++;
                    }
                }
            }
            return 0;
        case 55:
            scriptptr--;
            while( isaltok(*textptr) == 0 )
            {
                if(*textptr == 0x0a) line_number++;
                textptr++;
                if( *textptr == 0 ) break;
            }
            j = 0;
            while( isaltok(*textptr) )
            {
                tempbuf[j] = *(textptr++);
                j++;
            }
            tempbuf[j] = '\0';

            fp = kopen4load(tempbuf,loadfromgrouponly);
            if(fp == 0)
            {
                error++;
                debug_line((unsigned)source_name,0x2e0);printf(text_21d0,line_number,label+(labelcnt<<6));
                return 0;
            }

            j = kfilelength(fp);

            debug_line((unsigned)source_name,0x2e6);printf(text_21f8,tempbuf);

            temp_line_number = line_number;
            line_number = 1;
            temp_ifelse_check = checking_ifelse;
            checking_ifelse = 0;
            origtptr = textptr;
            textptr = last_used_text+last_used_size;

            *(textptr+j) = 0;

            kread(fp,(char *)textptr,j);
            kclose(fp);

            do
                done = parsecommand();
            while( done == 0 );

            textptr = origtptr;
            total_lines += line_number;
            line_number = temp_line_number;
            checking_ifelse = temp_ifelse_check;

            return 0;
        case 24:
            if( parsing_actor || parsing_state )
                transnum();
            else
            {
                scriptptr--;
                getlabel();

                for(i=0;i<NUMKEYWORDS;i++)
                    if( strcmp( label+(labelcnt<<6),keyw[i]) == 0 )
                    {
                        error++;
                        debug_line((unsigned)source_name,0x30b);printf(text_220c,line_number,label+(labelcnt<<6));
                        return 0;
                    }

                for(i=0;i<labelcnt;i++)
                    if( strcmp(label+(labelcnt<<6),label+(i<<6)) == 0 )
                    {
                        warning++;
                        debug_line((unsigned)source_name,0x313);printf(text_223c,line_number,label+(labelcnt<<6));
                        break;
                    }

                if(i == labelcnt)
                    labelcode[labelcnt++] = (long) scriptptr;

                for(j=0;j<3;j++)
                {
                    if(keyword() >= 0) break;
                    if(j == 2)
                    {
                        k = 0;
                        while(keyword() == -1)
                        {
                            transnum();
                            scriptptr--;
                            k |= *scriptptr;
                        }
                        *scriptptr = k;
                        scriptptr++;
                        return 0;
                    }
                    else transnum();
                }
                for(k=j;k<3;k++)
                {
                    *scriptptr = 0;
                    scriptptr++;
                }
            }
            return 0;

        case 7:
            if( parsing_actor || parsing_state )
                transnum();
            else
            {
                scriptptr--;
                getlabel();
                // Check to see it's already defined

                for(i=0;i<NUMKEYWORDS;i++)
                    if( strcmp( label+(labelcnt<<6),keyw[i]) == 0 )
                    {
                        error++;
                        debug_line((unsigned)source_name,0x341);printf(text_226c,line_number,label+(labelcnt<<6));
                        return 0;
                    }

                for(i=0;i<labelcnt;i++)
                    if( strcmp(label+(labelcnt<<6),label+(i<<6)) == 0 )
                    {
                        warning++;
                        debug_line((unsigned)source_name,0x349);printf(text_229c,line_number,label+(labelcnt<<6));
                        break;
                    }

                if(i == labelcnt)
                    labelcode[labelcnt++] = (long) scriptptr;

                for(j=0;j<5;j++)
                {
                    if(keyword() >= 0) break;
                    transnum();
                }
                for(k=j;k<5;k++)
                {
                    *scriptptr = 0;
                    scriptptr++;
                }
            }
            return 0;

        case 1:
            if( parsing_state )
            {
                debug_line((unsigned)source_name,0x360);printf(text_22d0,line_number);
                error++;
            }

            if( parsing_actor )
            {
                debug_line((unsigned)source_name,0x366);printf(text_2300,line_number);
                error++;
            }

            num_squigilly_brackets = 0;
            scriptptr--;
            parsing_actor = scriptptr;

            transnum();
            scriptptr--;
            actorscrptr[*scriptptr] = parsing_actor;

            for(j=0;j<4;j++)
            {
                *(parsing_actor+j) = 0;
                if(j == 3)
                {
                    j = 0;
                    while(keyword() == -1)
                    {
                        transnum();
                        scriptptr--;
                        j |= *scriptptr;
                    }
                    *scriptptr = j;
                    scriptptr++;
                    break;
                }
                else
                {
                    if(keyword() >= 0)
                    {
                        scriptptr += (4-j);
                        break;
                    }
                    transnum();

                    *(parsing_actor+j) = *(scriptptr-1);
                }
            }

            checking_ifelse = 0;

            return 0;

        case 98:

            if( parsing_state )
            {
                debug_line((unsigned)source_name,0x397);printf(text_2330,line_number);
                error++;
            }

            if( parsing_actor )
            {
                debug_line((unsigned)source_name,0x39d);printf(text_2364,line_number);
                error++;
            }

            num_squigilly_brackets = 0;
            scriptptr--;
            parsing_actor = scriptptr;

            transnum();
            scriptptr--;
            j = *scriptptr;

            transnum();
            scriptptr--;
            actorscrptr[*scriptptr] = parsing_actor;
            actortype[*scriptptr] = j;

            for(j=0;j<4;j++)
            {
                *(parsing_actor+j) = 0;
                if(j == 3)
                {
                    j = 0;
                    while(keyword() == -1)
                    {
                        transnum();
                        scriptptr--;
                        j |= *scriptptr;
                    }
                    *scriptptr = j;
                    scriptptr++;
                    break;
                }
                else
                {
                    if(keyword() >= 0)
                    {
                        scriptptr += (4-j);
                        break;
                    }
                    transnum();

                    *(parsing_actor+j) = *(scriptptr-1);
                }
            }

            checking_ifelse = 0;

            return 0;



        case 11:
        case 13:
        case 25:
        case 31:
        case 40:
        case 52:
        case 69:
        case 74:
        case 77:
        case 80:
        case 86:
        case 88:
        case 68:
        case 100:
        case 101:
        case 102:
        case 103:
        case 105:
        case 113:
        case 114:
        case 140:
        case 142:
            transnum();
            return 0;

        case 2:
        case 23:
        case 28:
        case 99:
        case 37:
        case 48:
        case 58:
            transnum();
            transnum();
            break;
        case 50:
            transnum();
            transnum();
            transnum();
            transnum();
            transnum();
            break;
        case 10:
            if( checking_ifelse )
            {
                checking_ifelse--;
                tempscrptr = scriptptr;
                scriptptr++; //Leave a spot for the fail location
                parsecommand();
                *tempscrptr = (long) scriptptr;
            }
            else
            {
                scriptptr--;
                warning++;
                debug_line((unsigned)source_name,0x407);printf(text_2398,line_number);
            }

            return 0;

        case 75:
            transnum();
        case 3:
        case 8:
        case 9:
        case 21:
        case 33:
        case 34:
        case 35:
        case 41:
        case 46:
        case 53:
        case 56:
        case 59:
        case 62:
        case 72:
        case 73:
//        case 74:
        case 78:
        case 85:
        case 94:
        case 119:
        case 120:
        case 127:
        case 128:
            transnum();
        case 43:
        case 44:
        case 49:
        case 5:
        case 6:
        case 27:
        case 26:
        case 45:
        case 51:
        case 63:
        case 64:
        case 65:
        case 67:
        case 70:
        case 71:
        case 81:
        case 82:
        case 90:
        case 91:
        case 109:
        case 110:
        case 111:
        case 112:
        case 129:
        case 130:
        case 131:
        case 132:
        case 134:
        case 135:
        case 145:

            if(tw == 51)
            {
                j = 0;
                do
                {
                    transnum();
                    scriptptr--;
                    j |= *scriptptr;
                }
                while(keyword() == -1);
                *scriptptr = j;
                scriptptr++;
            }

            tempscrptr = scriptptr;
            scriptptr++; //Leave a spot for the fail location

            do
            {
                j = keyword();
                if(j == 20 || j == 39)
                    parsecommand();
            } while(j == 20 || j == 39);

            parsecommand();

            *tempscrptr = (long) scriptptr;

            checking_ifelse++;
            return 0;
        case 29:
            num_squigilly_brackets++;
            do
                done = parsecommand();
            while( done == 0 );
            return 0;
        case 30:
            num_squigilly_brackets--;
            if( num_squigilly_brackets < 0 )
            {
                debug_line((unsigned)source_name,0x46a);printf(text_23d0,line_number);
                error++;
            }
            return 1;
        case 76:
            scriptptr--;
            j = 0;
            while( *textptr != 0x0a )
            {
                betaname[j] = *textptr;
                j++; textptr++;
            }
            betaname[j] = 0;
            return 0;
        case 20:
            scriptptr--; //Negate the rem
            while( *textptr != 0x0a )
                textptr++;

            // line_number++;
            return 0;

        case 107:
            scriptptr--;
            transnum();
            scriptptr--;
            j = *scriptptr;
            while( *textptr == ' ' ) textptr++;

            i = 0;

            while( *textptr != 0x0a )
            {
                volume_names[j][i] = toupper(*textptr);
                textptr++,i++;
                if(i >= 32)
                {
                    debug_line((unsigned)source_name,0x48f);printf(text_23fc,line_number);
                    error++;
                    while( *textptr != 0x0a ) textptr++;
                    break;
                }
            }
            volume_names[j][i-1] = '\0';
            return 0;
        case 108:
            scriptptr--;
            transnum();
            scriptptr--;
            j = *scriptptr;
            while( *textptr == ' ' ) textptr++;

            i = 0;

            while( *textptr != 0x0a )
            {
                skill_names[j][i] = toupper(*textptr);
                textptr++,i++;
                if(i >= 32)
                {
                    debug_line((unsigned)source_name,0x4a6);printf(text_2440,line_number);
                    error++;
                    while( *textptr != 0x0a ) textptr++;
                    break;
                }
            }
            skill_names[j][i-1] = '\0';
            return 0;

        case 0:
            scriptptr--;
            transnum();
            scriptptr--;
            j = *scriptptr;
            transnum();
            scriptptr--;
            k = *scriptptr;
            while( *textptr == ' ' ) textptr++;

            i = 0;
            while( *textptr != ' ' && *textptr != 0x0a )
            {
                level_file_names[j*7+k][i] = *textptr;
                textptr++,i++;
                if(i > 127)
                {
                    debug_line((unsigned)source_name,0x4c2);printf(text_2484,line_number);
                    error++;
                    while( *textptr != ' ') textptr++;
                    break;
                }
            }
            level_names[j*7+k][i-1] = '\0';

            while( *textptr == ' ' ) textptr++;

            partime[j*7+k] =
                (((*(textptr+0)-'0')*10+(*(textptr+1)-'0'))*26*60)+
                (((*(textptr+3)-'0')*10+(*(textptr+4)-'0'))*26);

            textptr += 5;
            while( *textptr == ' ' ) textptr++;

            designertime[j*7+k] =
                (((*(textptr+0)-'0')*10+(*(textptr+1)-'0'))*26*60)+
                (((*(textptr+3)-'0')*10+(*(textptr+4)-'0'))*26);

            textptr += 5;
            while( *textptr == ' ' ) textptr++;

            i = 0;

            while( *textptr != 0x0a )
            {
                level_names[j*7+k][i] = toupper(*textptr);
                textptr++,i++;
                if(i >= 32)
                {
                    debug_line((unsigned)source_name,0x4ea);printf(text_24cc,line_number);
                    error++;
                    while( *textptr != 0x0a ) textptr++;
                    break;
                }
            }
            level_names[j*7+k][i-1] = '\0';
            return 0;

        case 79:
            scriptptr--;
            transnum();
            k = *(scriptptr-1);
            if(k >= NUMOFFIRSTTIMEACTIVE)
            {
                debug_line((unsigned)source_name,0x4fb);printf(text_2510,line_number,NUMOFFIRSTTIMEACTIVE);
                error++;
            }
            scriptptr--;
            i = 0;
            while( *textptr == ' ' )
                textptr++;

            while( *textptr != 0x0a )
            {
                fta_quotes[k][i] = *textptr;
                textptr++,i++;
                if(i >= 64)
                {
                    debug_line((unsigned)source_name,0x509);printf(text_2550,line_number);
                    error++;
                    while( *textptr != 0x0a ) textptr++;
                    break;
                }
            }
            fta_quotes[k][i] = '\0';
            return 0;
        case 57:
            scriptptr--;
            transnum();
            k = *(scriptptr-1);
            if(k >= NUM_SOUNDS)
            {
                debug_line((unsigned)source_name,0x517);printf(text_258c,line_number,NUM_SOUNDS);
                error++;
            }
            scriptptr--;
            i = 0;
            while( *textptr == ' ')
                textptr++;

            while( *textptr != ' ' )
            {
                sounds[k][i] = *textptr;
                textptr++,i++;
                if(i >= 13)
                {
                    puts(sounds[k]);
                    debug_line((unsigned)source_name,0x526);printf(text_25bc,line_number);
                    error++;
                    while( *textptr != ' ' ) textptr++;
                    break;
                }
            }
            sounds[k][i] = '\0';

            transnum();
            soundps[k] = *(scriptptr-1);
            scriptptr--;
            transnum();
            soundpe[k] = *(scriptptr-1);
            scriptptr--;
            transnum();
            soundpr[k] = *(scriptptr-1);
            scriptptr--;
            transnum();
            soundm[k] = *(scriptptr-1);
            scriptptr--;
            transnum();
            soundvo[k] = *(scriptptr-1);
            scriptptr--;
            return 0;
        
        case 4:
            if( parsing_actor == 0 )
            {
                debug_line((unsigned)source_name,0x542);printf(text_2600,line_number);
                error++;
            }
//            else
            {
                if( num_squigilly_brackets > 0 )
                {
                    debug_line((unsigned)source_name,0x549);printf(text_263c,line_number);
                    error++;
                }
                parsing_actor = 0;
            }

            return 0;
        case 12:
        case 16:
        case 84:
//        case 21:
        case 22:    //KILLIT
        case 36:
        case 38:
        case 42:
        case 47:
        case 61:
        case 66:
        case 83:
        case 95:
        case 96:
        case 97:
        case 104:
        case 106:
        case 115:
        case 116:
        case 117:
        case 118:
        case 121:
        case 122:
        case 123:
        case 124:
        case 125:
        case 126:
        case 133:
        case 136:
        case 137:
        case 138:
        case 139:
        case 141:
        case 143:
        case 144:
        case 146:
            return 0;
        case 60:
            j = 0;
            while(j < 34)
            {
                transnum();
                scriptptr--;

                switch(j)
                {
                    case 0:
                        ud.const_visibility = *scriptptr;
                        break;
                    case 1:
                        impact_damage = *scriptptr;
                        break;
                    case 2:
                        max_player_health = *scriptptr;
                        break;
                    case 3:
                        max_armour_amount = *scriptptr;
                        break;
                    case 4:
                        respawnactortime = *scriptptr;break;
                    case 5:
                        respawnitemtime = *scriptptr;break;
                    case 6:
                        rdnkfriction = *scriptptr;break;
                    case 7:
                        gc = *scriptptr;break;
                    case 8:rpgblastradius = *scriptptr;break;
                    case 9:pipebombblastradius = *scriptptr;break;
                    case 10:shrinkerblastradius = *scriptptr; break;
                    case 11:powderkegblastradius = *scriptptr; break;
                    case 12:morterblastradius = *scriptptr;break;
                    case 13:bouncemineblastradius = *scriptptr;break;
                    case 14:seenineblastradius = *scriptptr;break;

                    case 15:
                    case 16:
                    case 17:
                    case 18:
                    case 19:
                    case 20:
                    case 21:
                    case 22:
                    case 23:
                    case 24:
                    case 25:
                        if(j == 24)
                            max_ammo_amount[11] = *scriptptr;
                        else if(j == 25)
                            max_ammo_amount[12] = *scriptptr;
                        else max_ammo_amount[j-14] = *scriptptr;
                        break;
                    case 26:
                        camerashitable = *scriptptr;
                        break;
                    case 27:
                        numfreezebounces = *scriptptr;
                        break;
                    case 28:
                        freezerhurtowner = *scriptptr;
                        break;
                    case 29:
                        spriteqamount = *scriptptr;
                        if(spriteqamount > 1024) spriteqamount = 1024;
                        else if(spriteqamount < 0) spriteqamount = 0;
                        break;
                    case 30:
                        lasermode = *scriptptr;
                        break;
                    case 31:
                        max_ammo_amount[RA13_WEAPON] = *scriptptr;
                        break;
                    case 32:
                        max_ammo_amount[RA14_WEAPON] = *scriptptr;
                        break;
                    case 33:
                        max_ammo_amount[RA16_WEAPON] = *scriptptr;
                        break;
                }
                j++;
            }
            scriptptr++;
            return 0;
    }
    return 0;
}



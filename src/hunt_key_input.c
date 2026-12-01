/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct control_info {int dx,dy,dz,dyaw,dpitch,droll;};
struct player {char prefix[0x2d4];short newowner;char gap2d6[0x266];unsigned char gm;char gap53d[0xe2];int mode;};
extern struct player players[16];
extern volatile unsigned char keys[256];
extern unsigned char input_blocked,menu_blocked,ready_to_send;
extern int multimode,record_state,hunt_request,level;
extern short requested_menu,myconnectindex,view_player;
void get_control_input(struct control_info *);
#pragma aux get_control_input modify exact [eax]
void randomize_hunt_population(void);
#pragma aux randomize_hunt_population modify exact [eax]
void flush_keyboard(void);
#pragma aux flush_keyboard modify exact [eax]
void stop_all_sounds(void);
#pragma aux stop_all_sounds modify exact [eax]
void change_menu(short);
#pragma aux change_menu modify exact [eax]
void select_hunt_weapon(short,int);
#pragma aux select_hunt_weapon modify exact [eax]
void hunt_player_sound(unsigned short);
#pragma aux hunt_player_sound modify exact [eax]
void hunt_action0_0(void);
#pragma aux hunt_action0_0 modify exact [eax]
void hunt_action0_1(void);
#pragma aux hunt_action0_1 modify exact [eax]
void hunt_action0_2(void);
#pragma aux hunt_action0_2 modify exact [eax]
void hunt_action0_3(void);
#pragma aux hunt_action0_3 modify exact [eax]
void hunt_action1_0(void);
#pragma aux hunt_action1_0 modify exact [eax]
void hunt_action1_1(void);
#pragma aux hunt_action1_1 modify exact [eax]
void hunt_action1_2(void);
#pragma aux hunt_action1_2 modify exact [eax]
void hunt_action1_3(void);
#pragma aux hunt_action1_3 modify exact [eax]
void hunt_action2_0(void);
#pragma aux hunt_action2_0 modify exact [eax]
void hunt_action2_1(void);
#pragma aux hunt_action2_1 modify exact [eax]
void hunt_action2_2(void);
#pragma aux hunt_action2_2 modify exact [eax]
void hunt_action2_3(void);
#pragma aux hunt_action2_3 modify exact [eax]
/* Reads and resets retain the original key order, menu gates and action calls. */
void hunt_key_input(void) {
    struct control_info info;
    get_control_input(&info);
    if(keys[101] || keys[56] || keys[54] || keys[42]) return;
    randomize_hunt_population();
    if((keys[1] || hunt_request) && !input_blocked && !menu_blocked && players[myconnectindex].newowner==-1 && (players[myconnectindex].gm&1)!=1 && !(players[myconnectindex].gm&16)) {
        flush_keyboard();
        stop_all_sounds();
        if(multimode<2 && record_state!=2) ready_to_send=0;
        if(players[myconnectindex].gm&4) {
            if(hunt_request) {
                hunt_request=0;
                change_menu(requested_menu);
            }
            else change_menu(50);
        }
        view_player=myconnectindex;
        players[myconnectindex].gm|=1;
        keys[1]=0;
    }
    if(keys[59]) {
        keys[59]=0;
        switch(players[myconnectindex].mode) {
            case 0:
            hunt_action0_0();
            break;
            case 1:
            case 2:
            hunt_action0_1();
            break;
            case 3:
            hunt_action0_2();
            break;
            case 4:
            hunt_action0_3();
            break;
        }
    }
    if(keys[60]) {
        keys[60]=0;
        switch(players[myconnectindex].mode) {
            case 0:
            hunt_action1_0();
            break;
            case 1:
            case 2:
            hunt_action1_1();
            break;
            case 3:
            hunt_action1_2();
            break;
            case 4:
            hunt_action1_3();
            break;
        }
    }
    if(keys[61]) {
        keys[61]=0;
        switch(players[myconnectindex].mode) {
            case 0:
            hunt_action2_0();
            break;
            case 1:
            case 2:
            hunt_action2_1();
            break;
            case 3:
            hunt_action2_2();
            break;
            case 4:
            hunt_action2_3();
            break;
        }
    }
    if(keys[62]) {
        keys[62]=0;
        select_hunt_weapon(myconnectindex,level);
    }
    if(keys[63]) {
        keys[63]=0;
        hunt_player_sound(40);
    }
    if(keys[64]) {
        keys[64]=0;
        hunt_player_sound(42);
    }
    if(keys[65]) {
        keys[65]=0;
        hunt_player_sound(41);
    }
    if(keys[66]) {
        keys[66]=0;
        hunt_player_sound(43);
    }
    if(keys[31]) keys[31]=0;
}

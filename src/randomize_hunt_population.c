/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern int hunt_pause;
extern int hunt_key_step;
extern unsigned char keys[256];
void secret_action1(void);
#pragma aux secret_action1 modify exact [eax]
void secret_action2(void);
#pragma aux secret_action2 modify exact [eax]
unsigned char zero_bh(unsigned char);
#pragma aux zero_bh = parm nomemory [bh] value [bh] modify exact [];
unsigned char zero_ch(unsigned char);
#pragma aux zero_ch = parm nomemory [ch] value [ch] modify exact [];
int step_dx(int);
#pragma aux step_dx = parm nomemory [edx] value [edx] modify exact [];
int selector_ax(int);
#pragma aux selector_ax = parm nomemory [eax] value [eax] modify exact [];
/* Legacy inventory name: this handles the hidden key sequence and action keys.
 * Zero-byte identities retain the original byte stores and switch selector. */
void randomize_hunt_population(void) {
    int step=hunt_key_step;
    switch(selector_ax(step)) {
        case 0:
        if(keys[31]) {
            keys[31]=zero_bh(0);
            step=step_dx(step)+1;
            hunt_key_step=step;
            return;
        }
        break;
        case 1:
        if(keys[25]) {
            keys[25]=zero_ch(0);
            step=step_dx(step)+1;
            hunt_key_step=step;
            return;
        }
        break;
        case 2:
        if(keys[24]) {
            keys[24]=zero_bh(0);
            step=step_dx(step)+1;
            hunt_key_step=step;
            return;
        }
        break;
        case 3:
        if(keys[19]) {
            keys[19]=zero_ch(0);
            step=step_dx(step)+1;
            hunt_key_step=step;
            return;
        }
        break;
        case 4:
        if(keys[37]) {
            keys[37]=zero_bh(0);
            step=step_dx(step)+1;
            hunt_key_step=step;
            return;
        }
        break;
        case 5:
        if(keys[2]) {
            keys[2]=0;
            *(unsigned char *)&hunt_pause^=1;
            step=0;
        }
        if(keys[3]) {
            keys[3]=zero_bh(0);
            hunt_key_step=step;
            secret_action1();
            step=0;
        }
        if(keys[4]) {
            keys[4]=zero_ch(0);
            hunt_key_step=step;
            secret_action2();
            step=0;
        }
        break;
    }
    hunt_key_step=step;
}

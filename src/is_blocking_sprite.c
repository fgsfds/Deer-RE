/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
struct sprite {
    int x,y,z;short cstat,picnum;signed char shade;unsigned char pal,clipdist,filler;
    unsigned char xrepeat,yrepeat;signed char xoffset,yoffset;
    short sectnum,statnum,ang,owner,xvel,yvel,zvel,lotag,hitag,extra;
};
extern struct sprite sprites[4096];
extern const char context_text[];
void trace_sprite_index(short,const char *);
#pragma aux trace_sprite_index modify exact [eax]
int is_blocking_sprite(short i) {
    trace_sprite_index(i,context_text);
    switch(sprites[i].picnum) {
        case 984:
        case 985:
        case 986:
        case 988:
        case 989:
        case 990:
        case 991:
        case 1028:
        case 1029:
        case 1030:
        case 1040:
        case 1041:
        case 1050:
        case 1051:
        case 1052:
        case 1053:
        case 1054:
        case 1055:
        case 1056:
        case 1057:
        case 1058:
        case 1059:
        case 1093:
        case 1094:
        case 1095:
        case 1096:
        case 1097:
        case 1098:
        case 1099:
        case 1100:
        case 1113:
        case 1114:
        case 1115:
        case 1116:
        case 1117:
        return 1;
        default:
        return 0;
    }
}

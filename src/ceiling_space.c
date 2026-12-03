struct sector {
    unsigned char prefix[20];
    unsigned short ceiling_flags, floor_flags, ceiling_picture;
    unsigned char shading[3], ceiling_palette;
    unsigned char x, y;
    unsigned short floor_picture;
    unsigned char tail[6];
};
extern struct sector sectors[];
typedef char sector_size_check[sizeof(struct sector) == 40 ? 1 : -1];
int ceiling_space(short index);
#pragma aux ceiling_space parm [eax] value [eax] modify exact [eax]
int ceiling_space(short index)
{
    if (!(sectors[index].ceiling_flags & 1)) return 0;
    if (sectors[index].ceiling_palette != 0) return 0;
    switch (sectors[index].ceiling_picture) {
    case 1022:
    case 1026:
        return 1;
    }
    return 0;
}

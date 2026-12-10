typedef unsigned int u32;

extern char lbl_802FACE0[];

void *fn_8023DD10(u32 index) {
    char *base;

    base = lbl_802FACE0;
    switch (index) {
    case 0:
        return base + 0x44;
    case 1:
        return base + 0x6A;
    case 4:
        return base + 0x90;
    case 5:
        return base + 0xB6;
    case 20:
        return base + 0x44;
    case 21:
        return base + 0x6A;
    case 8:
        return base + 0xDC;
    case 9:
        return base + 0x102;
    case 2:
        return base + 0x128;
    case 3:
        return base + 0x14E;
    case 16:
        return base + 0x90;
    case 17:
        return base + 0xB6;
    case 24:
        return base + 0x174;
    case 26:
        return base + 0x19A;
    default:
        return 0;
    }
}

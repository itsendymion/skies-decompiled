typedef unsigned short u16;
typedef unsigned int u32;

extern u16 lbl_80346888;

u16 fn_80234E58(void)
{
    if (lbl_80346888 <= 1) {
        return lbl_80346888;
    }

    switch (*(u32*)0x800000CC) {
    case 0:
        lbl_80346888 = (*(volatile u16*)0xCC00206E & 2) ? 1 : 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    default:
        lbl_80346888 = 0;
        break;
    }

    return lbl_80346888;
}

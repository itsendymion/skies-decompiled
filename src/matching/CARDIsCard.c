#include "src/matching/CARDTypes.h"

extern u16 lbl_80346938;
extern u32 lbl_802FB560[8];

s32 fn_8024863C(u32 id)
{
    u32 size;
    s32 sector_size;

    if ((id & 0xFFFF0000)
        && (id != 0x80000004 || lbl_80346938 == 0xFFFF)) {
        return 0;
    }

    if ((id & 3) != 0) {
        return 0;
    }

    size = id & 0xFC;
    switch (size) {
    case 4:
    case 8:
    case 16:
    case 32:
    case 64:
    case 128:
        break;
    default:
        return 0;
    }

    sector_size = lbl_802FB560[(id & 0x3800) >> 11];
    if (sector_size == 0) {
        return 0;
    }

    if ((size * 1024 * 1024 / 8) / sector_size < 8) {
        return 0;
    }

    return 1;
}

typedef signed int s32;
typedef unsigned char u8;

s32 fn_80249998(u8* record) {
    if (record[0] == 0xFF) {
        return -4;
    }

    if ((record[0x34] & 4) != 0) {
        return 0;
    }

    return -10;
}

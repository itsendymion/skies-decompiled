typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;

/*
 * Descends depth levels through child (+0x2C) from the display root, then
 * sets rotation X (+0x14) on that node and all its next (+0x30) siblings.
 */
void hierarchy_level_set_rotation_x(u8* arg0, s32 arg1, s32 arg2) {
    u8* node = arg0 + 8;
    s32 index = 0;
    s32 limit = (s16)arg1;

    while (index != limit && node != 0) {
        node = *(u8**)(node + 0x2C);
        index++;
    }

    while (node != 0) {
        *(s32*)(node + 0x14) = arg2;
        node = *(u8**)(node + 0x30);
    }
}

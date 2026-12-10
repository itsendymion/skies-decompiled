typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

/*
 * Descends depth levels through child (+0x2C) from the display root, then
 * masks the flags word of that node and all its next (+0x30) siblings.
 */
void hierarchy_level_mask_flags(u8* arg0, s32 arg1, u32 and_mask, u32 or_mask) {
    u8* node = arg0 + 8;
    s32 index = 0;
    s32 limit = (s16)arg1;

    while (index != limit && node != 0) {
        node = *(u8**)(node + 0x2C);
        index++;
    }

    while (node != 0) {
        u32* flags = (u32*)node;
        *flags = *flags & and_mask;
        *flags = *flags | or_mask;
        node = *(u8**)(node + 0x30);
    }
}

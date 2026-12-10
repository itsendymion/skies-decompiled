typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;

extern s32 fn_8025C6C4(const void *left, const void *right, u32 count);

s32 table_find_fixed_width(const void *base, const void *value, s32 count, s32 width)
{
    s32 index;
    const u8 *current;

    switch (width) {
    case 1:
        current = (const u8 *)base;
        for (index = 0; index < count; index++) {
            if (fn_8025C6C4(current, value, 1) == 0) {
                return index;
            }
            current += 1;
        }
        break;
    case 2:
        current = (const u8 *)base;
        for (index = 0; index < count; index++) {
            if (fn_8025C6C4(current, value, 2) == 0) {
                return index;
            }
            current += 2;
        }
        break;
    case 4:
        current = (const u8 *)base;
        for (index = 0; index < count; index++) {
            if (fn_8025C6C4(current, value, 4) == 0) {
                return index;
            }
            current += 4;
        }
        break;
    }

    return -1;
}

typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

extern s8 moon_stones_owned_mask(void);

u8 shop_moon_stone_step(u8 arg0, u8 arg1) {
    s32 mask = moon_stones_owned_mask();
    s32 index;
    s32 i;

    if (mask == 0) {
        return 0;
    }

    index = (s32)(s8)arg1 + (s32)(s8)arg0;
    if (index < 0) {
        index = 5;
    }
    if (index >= 6) {
        index = 0;
    }

    for (i = 0; i < 6; i++) {
        if (index == 7) {
            index = 0;
        }
        if (mask & (1 << index)) {
            return (u8)index;
        }
        index += (s32)(s8)arg0;
    }

    return arg1;
}

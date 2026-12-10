typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 game_progress[];
extern s32 item_base_price(s32 value);
extern s32 inventory_owned_count(s32 value);
extern void *menu_sound_play(s16 index);

u8 shop_buy_count_step(s32 mode, u8 current, s16 key) {
    u16 factor;
    u32 maximum;
    s32 upper;
    u32 result;

    factor = (u16)item_base_price(key);
    maximum = *(u32 *)(game_progress + 0x34C) / factor;
    if (maximum == 0) {
        return 0;
    }

    if (maximum > 0x63) {
        maximum = 0x63;
    }

    upper = 0x63 - (s8)inventory_owned_count(key);
    if (maximum > (u32)upper) {
        maximum = (u32)upper;
    }

    result = current;
    switch (mode) {
    case 4:
        if (result > 1) {
            result--;
        }
        break;
    case 8:
        if (result < maximum) {
            result++;
        }
        break;
    case 1:
        if (maximum + 1 < 10) {
            result = 1;
        } else {
            if (result < 10) {
                result = 1;
            } else {
                result -= 10;
            }
            if (result == 0) {
                result = 1;
            }
        }
        break;
    case 2:
        if (maximum + 1 < 10) {
            result = maximum;
        } else {
            result += 10;
            if (result >= maximum + 1) {
                result = maximum;
            }
        }
        break;
    }

    if (result != current) {
        menu_sound_play(0);
    }
    return result;
}

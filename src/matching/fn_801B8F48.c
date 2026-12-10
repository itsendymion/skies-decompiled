typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern s32 item_price_scale(s32 value);
extern s32 item_base_price(s32 value);
extern s32 inventory_owned_count(s32 value);
extern s32 shop_equipped_count(s32 value);
extern void *menu_sound_play(s16 index);

s32 shop_sell_count_step(s32 mode, s16 *count, s16 key) {
    u8 price;
    u32 unit;
    s16 current;
    s32 upper;

    price = item_price_scale(key);
    if (price == 0) {
        unit = 0;
    } else {
        unit = ((u32)price * (u16)item_base_price(key)) / 100u;
    }
    if (unit == 0) {
        return -1;
    }

    upper = (s8)inventory_owned_count(key) - (u16)shop_equipped_count(key);
    current = *count;
    switch (mode) {
    case 4:
        if (current > 1) {
            *count = current - 1;
        }
        break;
    case 8:
        if ((u32)current < (u32)upper) {
            *count = current + 1;
        }
        break;
    case 1:
        if ((u32)(upper + 1) < 10) {
            *count = 1;
        } else {
            if (current < 10) {
                *count = 1;
            } else {
                *count = current - 10;
            }
            if (*count == 0) {
                *count = 1;
            }
        }
        break;
    case 2:
        if ((u32)(upper + 1) < 10) {
            *count = upper;
        } else {
            *count = current + 10;
            if ((u32)*count >= (u32)(upper + 1)) {
                *count = upper;
            }
            if (*count == 0) {
                *count = 1;
            }
        }
        break;
    }

    if ((u32)current != (u32)*count) {
        menu_sound_play(0);
    }
    return unit * (u16)*count;
}

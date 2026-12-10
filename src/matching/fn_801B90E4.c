typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern int item_price_scale(s16 value);
extern int item_base_price(s16 value);

u32 item_sell_price(int value)
{
    u8 scale;
    u16 factor;

    value = (s16)value;
    scale = item_price_scale(value);

    if (scale == 0) {
        return 0;
    }

    factor = item_base_price(value);
    return ((u32)scale * factor) / 100;
}

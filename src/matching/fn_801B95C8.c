typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Item {
    s16 id_00;
    s8 count_02;
    s8 pad_03;
} Item;

typedef struct Inventory {
    u8 pad_000[0x994];
    Item group_994[30];
    Item group_A0C[40];
    Item group_AAC[40];
} Inventory;

extern Inventory game_progress;

extern s32 item_price_scale(s32 id);
extern s32 item_base_price(s32 id);
extern u16 shop_equipped_count(s32 id);

/*
 * Body of the accepted same-unit function item_sell_price (scale * factor / 100),
 * which retail inlines at each of the three uses below.
 */
static inline u32 item_sell_value(int value)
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

/*
 * Clears the 110-entry list and appends every occupied item of the 0xA0C and
 * 0xAAC groups (40 slots each) that has a non-zero value and more copies held
 * than shop_equipped_count reports in use, then every occupied item of the 0x994 group
 * (30 slots) with a non-zero value. Returns the number of entries written.
 */
s32 shop_list_buy_back_items(Item **out)
{
    u32 n;
    Item **p;
    u32 i;
    Item *items0;
    Item *items1;
    Item *items2;
    s32 found;

    p = out;
    for (n = 0; n < 110; n++) {
        *p++ = 0;
    }
    found = 0;
    items0 = game_progress.group_A0C;
    for (i = 0; i < 40; items0++, i++) {
        if (items0->id_00 == -1) {
            continue;
        }
        if (item_sell_value((u16)items0->id_00) != 0 && items0->count_02 - shop_equipped_count(items0->id_00) > 0) {
            *out++ = items0;
            found++;
        }
    }
    items1 = game_progress.group_AAC;
    for (i = 0; i < 40; items1++, i++) {
        if (items1->id_00 == -1) {
            continue;
        }
        if (item_sell_value((u16)items1->id_00) != 0 && items1->count_02 - shop_equipped_count(items1->id_00) > 0) {
            *out++ = items1;
            found++;
        }
    }
    items2 = game_progress.group_994;
    for (i = 0; i < 30; items2++, i++) {
        if (items2->id_00 == -1) {
            continue;
        }
        if (item_sell_value((u16)items2->id_00) != 0) {
            *out++ = items2;
            found++;
        }
    }
    return found;
}

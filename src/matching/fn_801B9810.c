typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShopListSellableItemsItem {
    s16 id_00;
    s8 needed_02;
    s8 pad_03;
} ShopListSellableItemsItem;

extern s32 shop_equipped_count(s16 id);
extern s32 item_price_scale(s16 id);
extern s32 item_base_price(s16 id);

s32 shop_list_sellable_items(ShopListSellableItemsItem *items, ShopListSellableItemsItem **out, u32 count)
{
    u32 n;
    ShopListSellableItemsItem **p;
    u32 i;
    s32 found;
    s16 id;
    u32 kind;
    u32 value;

    p = out;
    for (n = 0; n < count; n++) {
        *p++ = 0;
    }
    for (i = 0, found = 0; i < count; items++, i++) {
        if (items->id_00 == -1) {
            continue;
        }
        if (items->needed_02 - (u16)shop_equipped_count(items->id_00) <= 0) {
            continue;
        }
        id = (u16)items->id_00;
        kind = (u8)item_price_scale(id);
        if (kind == 0) {
            value = 0;
        } else {
            value = ((u16)item_base_price(id) * kind) / 100;
        }
        if (value != 0) {
            *out++ = items;
            found++;
        }
    }
    return found;
}

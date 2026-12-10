typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef struct Item {
    s16 id;
    s8 count;
    u8 other;
} Item;
extern s8 *ship_party_record(void);
extern s32 ship_item_usable_index(s32 mode, Item *items, s32 index);
static inline s32 capacity(s32 mode) {
    s32 count = 0;
    switch (mode) {
    case 0:
        count = 30;
        break;
    case 1:
        count = 80;
        break;
    }
    return count;
}
s32 ship_item_page_collect(s8 *output, s32 mode, s32 page) {
    s8 *dest;
    s32 limit;
    s32 found;
    s32 valid;
    s32 skip;
    Item *items;
    s32 i;
    s8 *base;
    s32 count;
    count = 0;
    items = 0;
    switch (mode) {
    case 0:
        base = ship_party_record();
        if (base != 0) items = (Item *)(base + 0x14E);
        break;
    case 1:
        base = ship_party_record();
        if (base != 0) items = (Item *)(base + 0xE);
        break;
    }
    if (items != 0 && output != 0) {
        limit = capacity(mode);
        skip = page * 6;
        for (i = 0; i < limit && skip > 0; i++) {
            found = 0;
            if (items != 0 && ship_item_usable_index(mode, items, i) >= 0)
                found = 1;
            if (found)
                skip--;
        }
        dest = output;
        for (count = 0; i < limit && count < 6; i++) {
            valid = 0;
            if (items != 0) {
                if (ship_item_usable_index(mode, items, i) >= 0)
                    valid = 1;
            }
            if (valid) {
                *dest = i;
                count++;
                dest++;
            }
        }
        for (i = count; i < 6; i++)
            output[i] = -1;
    }
    return count;
}

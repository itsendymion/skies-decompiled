typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern u8 weapon_records[];
extern u8 armor_records[];
extern u8 accessory_records[];
extern u8 item_records[];
extern u8 key_item_records[];
extern u8 ship_cannon_records[];
extern u8 ship_accessory_records[];
extern u8 ship_item_records[];

extern u32 item_category(s32 arg0);

/*
 * Returns the id's 8-bit price scale from its bucket's metadata row
 * (price = scale * item_base_price(id) / 100). Each constant folds in the
 * bucket's first id and the field offset.
 */
s32 item_price_scale(s32 arg0) {
    switch (item_category(arg0)) {
    case 0:
        return weapon_records[((s16)arg0 * 0x20) + 0x12];
    case 1:
        return armor_records[((s16)arg0 * 0x28) - 0xC6E]; /* row id - 0x50, byte +0x12 */
    case 2:
        return accessory_records[((s16)arg0 * 0x28) - 0x18EE];
    case 3:
        return item_records[((s16)arg0 * 0x24) - 0x21AB];
    case 4:
        return key_item_records[((s16)arg0 * 0x16) - 0x1B6F];
    case 5:
        return ship_cannon_records[((s16)arg0 * 0x24) - 0x3820];
    case 6:
        return ship_accessory_records[((s16)arg0 * 0x28) - 0x449C];
    case 7:
        return ship_item_records[((s16)arg0 * 0x24) - 0x4368];
    }

    return 0;
}

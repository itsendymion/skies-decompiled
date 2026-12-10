typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;

extern u16 weapon_records[];
extern u16 armor_records[];
extern u16 accessory_records[];
extern u16 item_records[];
extern u16 key_item_records[];
extern u16 ship_cannon_records[];
extern u16 ship_accessory_records[];
extern u16 ship_item_records[];

extern unsigned int item_category(s32 arg0);

/*
 * Returns the id's 16-bit base price from its bucket's metadata row
 * (u16-indexed; constants fold in the bucket's first id and the field).
 */
s32 item_base_price(s32 arg0) {
    switch (item_category(arg0)) {
    case 0:
        return weapon_records[((s16)arg0 * 0x10) + 0xB];
    case 1:
        return armor_records[((s16)arg0 * 0x14) - 0x635]; /* row id - 0x50, halfword at +0x16 */
    case 2:
        return accessory_records[((s16)arg0 * 0x14) - 0xC75];
    case 3:
        return item_records[((s16)arg0 * 0x12) - 0x10D4];
    case 4:
        return key_item_records[((s16)arg0 * 0xB) - 0xDB6];
    case 5:
        return ship_cannon_records[((s16)arg0 * 0x12) - 0x1C11];
    case 6:
        return ship_accessory_records[((s16)arg0 * 0x14) - 0x224F];
    case 7:
        return ship_item_records[((s16)arg0 * 0x12) - 0x21B5];
    }

    return 0;
}

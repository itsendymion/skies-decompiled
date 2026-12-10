typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

extern u8 weapon_records[];
extern u8 armor_records[];
extern u8 accessory_records[];
extern u8 item_records[];
extern u8 key_item_records[];
extern u8 ship_cannon_records[];
extern u8 ship_accessory_records[];
extern u8 ship_item_records[];
extern s32 item_category(s32 value);

s32 inventory_compare_first_key(s16 *first, s16 *second)
{
    u8 value1;
    u8 value2;
    s16 id1;
    s16 id2;

    id1 = *first;
    id2 = *second;
    if (id1 == -1 && id2 == -1) {
        return 0;
    }
    if (id1 == -1) {
        return 1;
    }
    if (id2 == -1) {
        return -1;
    }

    switch (item_category(id1)) {
    case 0:
        value1 = weapon_records[id1 * 0x20 + 0x14];
        value2 = weapon_records[id2 * 0x20 + 0x14];
        break;
    case 1:
        value1 = armor_records[id1 * 0x28 - 0xC6C];
        value2 = armor_records[id2 * 0x28 - 0xC6C];
        break;
    case 2:
        value1 = accessory_records[id1 * 0x28 - 0x18EC];
        value2 = accessory_records[id2 * 0x28 - 0x18EC];
        break;
    case 3:
        value1 = item_records[id1 * 0x24 - 0x21A9];
        value2 = item_records[id2 * 0x24 - 0x21A9];
        break;
    case 4:
        value1 = key_item_records[id1 * 0x16 - 0x1B6D];
        value2 = key_item_records[id2 * 0x16 - 0x1B6D];
        break;
    case 5:
        value1 = ship_cannon_records[id1 * 0x24 - 0x381E];
        value2 = ship_cannon_records[id2 * 0x24 - 0x381E];
        break;
    case 6:
        value1 = ship_accessory_records[id1 * 0x28 - 0x449A];
        value2 = ship_accessory_records[id2 * 0x28 - 0x449A];
        break;
    case 7:
        value1 = ship_item_records[id1 * 0x24 - 0x4366];
        value2 = ship_item_records[id2 * 0x24 - 0x4366];
        break;
    }

    return value1 - value2;
}

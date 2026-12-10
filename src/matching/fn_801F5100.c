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

extern s32 item_category(s16 value);

s32 inventory_compare_second_key(s16 *arg0, s16 *arg1) {
    u8 result0;
    u8 result1;
    s16 value0;
    s16 value1;

    value0 = *arg0;
    value1 = *arg1;
    if ((value0 == -1) && (value1 == -1)) {
        return 0;
    }
    if (value0 == -1) {
        return 1;
    }
    if (value1 == -1) {
        return -1;
    }

    switch (item_category(value0)) {
    case 0:
        result0 = weapon_records[value0 * 0x20 + 0x13];
        result1 = weapon_records[value1 * 0x20 + 0x13];
        break;
    case 1:
        result0 = armor_records[value0 * 0x28 - 0xC6D];
        result1 = armor_records[value1 * 0x28 - 0xC6D];
        break;
    case 2:
        result0 = accessory_records[value0 * 0x28 - 0x18ED];
        result1 = accessory_records[value1 * 0x28 - 0x18ED];
        break;
    case 3:
        result0 = item_records[value0 * 0x24 - 0x21AA];
        result1 = item_records[value1 * 0x24 - 0x21AA];
        break;
    case 4:
        result0 = key_item_records[value0 * 0x16 - 0x1B6E];
        result1 = key_item_records[value1 * 0x16 - 0x1B6E];
        break;
    case 5:
        result0 = ship_cannon_records[value0 * 0x24 - 0x381F];
        result1 = ship_cannon_records[value1 * 0x24 - 0x381F];
        break;
    case 6:
        result0 = ship_accessory_records[value0 * 0x28 - 0x449B];
        result1 = ship_accessory_records[value1 * 0x28 - 0x449B];
        break;
    case 7:
        result0 = ship_item_records[value0 * 0x24 - 0x4367];
        result1 = ship_item_records[value1 * 0x24 - 0x4367];
        break;
    }

    return result0 - result1;
}

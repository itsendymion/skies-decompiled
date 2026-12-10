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

void *item_data_row(s16 value)
{
    void *result;

    if (value == -1) {
        return 0;
    }

    switch (item_category(value)) {
    case 0:
        result = weapon_records + value * 0x20;
        break;
    case 1:
        result = armor_records + (value - 0x50) * 0x28;
        break;
    case 2:
        result = accessory_records + (value - 0xA0) * 0x28;
        break;
    case 3:
        result = item_records + (value - 0xF0) * 0x24;
        break;
    case 4:
        result = key_item_records + (value - 0x140) * 0x16;
        break;
    case 5:
        result = ship_cannon_records + (value - 0x190) * 0x24;
        break;
    case 6:
        result = ship_accessory_records + (value - 0x1B8) * 0x28;
        break;
    case 7:
        result = ship_item_records + (value - 0x1E0) * 0x24;
        break;
    default:
        result = 0;
        break;
    }

    return result;
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

extern s16 magic_records[];
extern s16 item_records[];
extern s16 ship_item_records[];
extern s16 crew_records[];
extern u8 *ship_battle_table;

void ship_selector_table_destination(s8 *selector, s32 index) {
    u8 *base;
    u8 *dest;
    s32 value;

    if (selector[1] == 0) {
        base = ship_battle_table;
        dest = base + (index * 0x90) + 0x124;
    } else {
        base = ship_battle_table;
        dest = base + (index * 0x90) + 0x5A4;
    }

    value = (s32)selector;
    switch (selector[0]) {
        case 5:
            value = magic_records[(*(s16 *)(selector + 8) * 0x18) + 0x15];
            break;
        case 1:
            value = ship_item_records[(*(s16 *)(selector + 8) * 0x12) - 0x21B2];
            break;
        case 2:
            value = item_records[(*(s16 *)(selector + 8) * 0x12) - 0x10D2];
            break;
        case 7:
            value = crew_records[(*(s16 *)(selector + 8) * 0x12) + 0x0E];
            break;
    }

    *(s32 *)(dest + 8) = value * 10;
}

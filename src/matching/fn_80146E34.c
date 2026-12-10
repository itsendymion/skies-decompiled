typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

extern s16 *ship_battle_table;
extern s16 magic_records[];
extern s16 item_records[];
extern s16 ship_item_records[];
extern s16 crew_records[];

void ship_record_add_selector_amount(s8* selector, s32 index, s32 amount) {
    switch (selector[0]) {
    case 5:
        amount = magic_records[(*(s16 *)(selector + 8) * 0x18) + 0x15];
        break;
    case 1:
        amount = ship_item_records[(*(s16 *)(selector + 8) * 0x12) - 0x21B2];
        break;
    case 2:
        amount = item_records[(*(s16 *)(selector + 8) * 0x12) - 0x10D2];
        break;
    case 7:
        amount = crew_records[(*(s16 *)(selector + 8) * 0x12) + 0x0E];
        break;
    }

    ship_battle_table[(index * 0x48) + 0x93] += amount;
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

extern u8 *ship_party_record(void);
extern s16 magic_records[];
extern s16 item_records[];
extern s16 ship_item_records[];
extern s16 crew_records[];

void ship_card_apply_selector_amount(s8 *selector) {
    s32 amount;
    s8 *entry;
    u8 *state;

    state = ship_party_record();
    entry = (s8 *)(state + ((s32)selector[2] * 0x1C) + 0x1C6);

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

    entry[0x0E] += amount;
    if (entry[0x0E] > entry[0x0D]) {
        entry[0x0E] = entry[0x0D];
    }
}

typedef signed int s32;
typedef signed char s8;
typedef unsigned int u32;
typedef unsigned char u8;

extern u8* ship_battle_table;

/*
 * Card effect handler 1 (card_effect_handlers): stores the side's +0x14 - +0x18
 * difference into word +8 of its indexed 0x90-byte record.
 */
void ship_card_effect_store_deficit(s8* selector, s32 index) {
    u8* base;
    u8* dest;
    u8* source;
    s32 value;

    if (selector[1] == 0) {
        base = ship_battle_table;
        source = *(u8**)(base + 0x20);
        dest = base + (index * 0x90) + 0x124;
    } else {
        base = ship_battle_table;
        source = *(u8**)(base + 0x24);
        dest = base + (index * 0x90) + 0x5A4;
    }

    /* retail's uninitialised amount: the card pointer left in r3 */
    value = (s32)selector;
    switch (selector[0]) {
        case 1:
        case 2:
        case 5:
        case 7:
            /* deficit */
            value = *(s32*)(source + 0x14) - *(s32*)(source + 0x18);
            break;
    }

    *(s32*)(dest + 8) = value;
}

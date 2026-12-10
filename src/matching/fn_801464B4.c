typedef signed char s8;
typedef unsigned char u8;

extern u8* ship_battle_table;

/*
 * Card effect handler 10 (card_effect_handlers): unless the card state (byte 7)
 * is 0 or 4, sets flag 0x04 on the card's side (+0x29 / +0x2A).
 */
void ship_card_effect_side_flag_04(s8* arg0) {
    s8 value = arg0[7];

    /* card state byte 7 */
    if (value == 0) {
        return;
    }
    if (value == 4) {
        return;
    }

    if (arg0[1] == 0) {
        ship_battle_table[0x29] |= 4;
    } else {
        ship_battle_table[0x2A] |= 4;
    }
}

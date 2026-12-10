typedef signed char s8;
typedef unsigned char u8;

extern u8* ship_battle_table;

/*
 * Card effect handler 9 (card_effect_handlers): unless the card state (byte 7)
 * is 0 or 4, sets flag 0x02 on the card's side; ship_card_effect_accumulate_damage skips damage
 * against a side with this flag.
 */
void ship_card_effect_side_flag_02(s8* arg0) {
    s8 value = arg0[7];

    /* card state byte 7 */
    if (value == 0) {
        return;
    }
    if (value == 4) {
        return;
    }

    if (arg0[1] == 0) {
        ship_battle_table[0x29] |= 2;
    } else {
        ship_battle_table[0x2A] |= 2;
    }
}

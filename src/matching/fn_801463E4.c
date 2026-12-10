extern unsigned char* ship_battle_table;

/*
 * Card effect handler 14 (card_effect_handlers): sets flag 0x40 on the card's
 * side (+0x29 player / +0x2A enemy); ship_battle_end_round doubles crew gain on it.
 */
void ship_card_effect_side_flag_40(void* object) {
    if ((signed char)((unsigned char*)object)[1] == 0) {
        ship_battle_table[0x29] |= 0x40;
    } else {
        ship_battle_table[0x2A] |= 0x40;
    }
}

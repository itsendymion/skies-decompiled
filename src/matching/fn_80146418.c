extern unsigned char* ship_battle_table;

/*
 * Card effect handler 13 (card_effect_handlers): sets flag 0x20 on the card's
 * side (+0x29 player / +0x2A enemy).
 */
void ship_card_effect_side_flag_20(void* object) {
    if ((signed char)((unsigned char*)object)[1] == 0) {
        ship_battle_table[0x29] |= 0x20;
    } else {
        ship_battle_table[0x2A] |= 0x20;
    }
}

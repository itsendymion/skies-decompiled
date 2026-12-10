extern unsigned char* ship_battle_table;

/*
 * Card effect handler 11 (card_effect_handlers): sets flag 0x08 on the card's
 * side (+0x29 player / +0x2A enemy); ship_card_score_clash reads the player bit.
 */
void ship_card_effect_side_flag_08(void* object) {
    if ((signed char)((unsigned char*)object)[1] == 0) {
        ship_battle_table[0x29] |= 8;
    } else {
        ship_battle_table[0x2A] |= 8;
    }
}

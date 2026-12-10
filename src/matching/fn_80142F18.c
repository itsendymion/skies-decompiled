typedef unsigned char u8;
typedef unsigned short u16;

extern u8 ship_battle_menu[];
extern u8 ship_menu_flag_saved;
extern u8 lbl_80346F61;

void ship_menu_record_reset(void) {
    u8 *state;

    state = ship_battle_menu;
    state[0x00] = 0;
    lbl_80346F61 = 0;
    state[0x01] = 0;
    state[0x02] = 0;
    state[0x03] = 0;
    state[0x04] = 0;
    state[0x05] = 0;
    state[0x06] = 0;
    state[0x07] = 0;
    state[0x08] = 0;
    state[0x09] = 0;
    state[0x0A] = 0;
    state[0x0B] = 0;
    state[0x10] = 0;
    state[0x11] = 0;
    state[0x12] = 0;
    state[0x13] = 0;
    state[0x14] = 0;
    state[0x15] = 0;
    *(u16 *)&state[0x16] = 0;
    *(u16 *)&state[0x18] = 0;
    *(u16 *)&state[0x1A] = 0;
    *(u16 *)&state[0x1C] = 0;
    *(u16 *)&state[0x1E] = 0;
    ship_menu_flag_saved = 0;
}

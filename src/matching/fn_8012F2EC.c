typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern u8 *ship_battle_list;
extern const f32 lbl_8034A4D8;

void ship_battle_list_reset_payload(void) {
    u8 *state = *(u8 **)(ship_battle_list + 0x24);

    state[0x02] = 0;
    (*(u16 **)(ship_battle_list + 0x24))[0x04 / 2] = 0x3F;
    (*(u8 **)(ship_battle_list + 0x24))[0x06] = 0;
    (*(u8 **)(ship_battle_list + 0x24))[0x07] = 1;
    (*(u8 **)(ship_battle_list + 0x24))[0x08] = 0;
    (*(u8 **)(ship_battle_list + 0x24))[0x09] = 0;
    (*(u32 **)(ship_battle_list + 0x24))[0x0C / 4] = 0;
    (*(s8 **)(ship_battle_list + 0x24))[0x24] = -1;
    (*(u8 **)(ship_battle_list + 0x24))[0x2A] = 7;
    (*(u32 **)(ship_battle_list + 0x24))[0x10 / 4] = 0;
    (*(s8 **)(ship_battle_list + 0x24))[0x25] = -1;
    (*(u8 **)(ship_battle_list + 0x24))[0x2B] = 7;
    (*(u32 **)(ship_battle_list + 0x24))[0x14 / 4] = 0;
    (*(s8 **)(ship_battle_list + 0x24))[0x26] = -1;
    (*(u8 **)(ship_battle_list + 0x24))[0x2C] = 7;
    (*(u32 **)(ship_battle_list + 0x24))[0x18 / 4] = 0;
    (*(s8 **)(ship_battle_list + 0x24))[0x27] = -1;
    (*(u8 **)(ship_battle_list + 0x24))[0x2D] = 7;
    (*(u32 **)(ship_battle_list + 0x24))[0x1C / 4] = 0;
    (*(s8 **)(ship_battle_list + 0x24))[0x28] = -1;
    (*(u8 **)(ship_battle_list + 0x24))[0x2E] = 7;
    (*(u32 **)(ship_battle_list + 0x24))[0x20 / 4] = 0;
    (*(s8 **)(ship_battle_list + 0x24))[0x29] = -1;
    (*(u8 **)(ship_battle_list + 0x24))[0x2F] = 7;
    (*(u8 **)(ship_battle_list + 0x24))[0x31] = 0;
    (*(u8 **)(ship_battle_list + 0x24))[0x32] = 0;
    (*(s8 **)(ship_battle_list + 0x24))[0x33] = -1;
    (*(f32 **)(ship_battle_list + 0x24))[0x34 / 4] = lbl_8034A4D8;
}

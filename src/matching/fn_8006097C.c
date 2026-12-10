typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

extern u8 battle_state[];

void battle_rumble_packet_set(const u8* input) {
    u8 adjustment;

    battle_state[0x16C] = 1;
    battle_state[0x16D] = input[1];
    adjustment = battle_state[0x16E] + input[2];
    battle_state[0x16E] = adjustment;

    if ((s8)adjustment < -7) {
        *(s8*)&battle_state[0x16E] = -7;
    } else if ((s8)adjustment > 7) {
        battle_state[0x16E] = 7;
    }

    battle_state[0x16F] = input[3];
    if (battle_state[0x16F] < 15) {
        battle_state[0x16F] = 15;
    } else if (battle_state[0x16F] > 59) {
        battle_state[0x16F] = 59;
    }

    battle_state[0x170] = input[4];
    if (battle_state[0x170] < 1) {
        battle_state[0x170] = 1;
    }
    if (battle_state[0x170] > 255) {
        battle_state[0x170] = 255;
    }

    *(u32*)&battle_state[0x6C] =
        *(u32*)&battle_state[0x6C] | 0x00200000;
}

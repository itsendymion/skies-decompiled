typedef unsigned char u8;
typedef signed int s32;

extern u8 battle_charashadow_counts[12];

void battle_field_bootstrap_state_reset(void) {
    s32 i;

    for (i = 0; i < 12; i++) {
        battle_charashadow_counts[i] = 0;
    }
}

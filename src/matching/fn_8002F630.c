typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleStateFlagsClearState {
    u8 pad_00[0x194];
    u32 flags_194[10];
} BattleStateFlagsClearState;

extern BattleStateFlagsClearState battle_state;

void battle_state_flags_clear(void) {
    s8 index;

    for (index = 0; index < 10; index += 5) {
        battle_state.flags_194[index + 0] = 0;
        battle_state.flags_194[index + 1] = 0;
        battle_state.flags_194[index + 2] = 0;
        battle_state.flags_194[index + 3] = 0;
        battle_state.flags_194[index + 4] = 0;
    }
}

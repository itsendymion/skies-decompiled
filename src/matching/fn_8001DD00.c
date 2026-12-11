typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleCharacterHistoryPushState {
    u8 pad_00[6];
    s16 kind_06;
    u8 pad_08[0x20];
    s8 slots_28[10];
} BattleCharacterHistoryPushState;

void battle_character_history_push(BattleCharacterHistoryPushState *state, s8 value) {
    s8 i;
    s8 k;
    s8 entry;

    switch (state->kind_06) {
    case 0xb:
    case 0x20:
        if (value <= 3) {
            entry = 0x12;
        }
        break;
    default:
        entry = value;
        break;
    }
    for (i = 0; i < 10; i++) {
        if (state->slots_28[i] < 0) {
            state->slots_28[i] = entry;
            break;
        }
    }
    if (i != 10) {
        return;
    }
    for (k = 0; k < 9; k++) {
        state->slots_28[k] = state->slots_28[k + 1];
    }
    state->slots_28[k] = entry;
}

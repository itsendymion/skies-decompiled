typedef signed short s16;
typedef unsigned int u32;

typedef struct IndexedStateRecord {
    s16 field_00;
    s16 type_02;
    s16 field_04;
    s16 value_06;
    u32 flags_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
} IndexedStateRecord;

typedef struct BattleCharacterMotionMatchesActionState {
    unsigned char pad_00[0x64];
    s16 value_64;
    unsigned char pad_66[0x76];
    IndexedStateRecord *records_DC;
    unsigned char pad_E0[0x10];
    u32 flags_F0;
    unsigned char pad_F4[0x110];
    s16 alternate_204;
} BattleCharacterMotionMatchesActionState;

typedef struct BattleCharacterMotionMatchesActionMiddle {
    unsigned char pad_00[0x4C];
    BattleCharacterMotionMatchesActionState *state_4C;
} BattleCharacterMotionMatchesActionMiddle;

typedef struct BattleCharacterMotionMatchesActionRoot {
    unsigned char pad_00[0x24];
    BattleCharacterMotionMatchesActionMiddle *middle_24;
} BattleCharacterMotionMatchesActionRoot;

extern int battle_actor_find_record(BattleCharacterMotionMatchesActionMiddle *middle, s16 mode, s16 variant);

int battle_character_motion_matches_action(BattleCharacterMotionMatchesActionRoot *root, s16 mode, s16 variant) {
    BattleCharacterMotionMatchesActionMiddle *middle = root->middle_24;
    BattleCharacterMotionMatchesActionState *state = middle->state_4C;
    int index;
    s16 value;

    if (state->flags_F0 & 2) {
        index = battle_actor_find_record(middle, mode, variant);

        if ((mode == 2 || mode == 7) && state->alternate_204 != 0) {
            value = state->records_DC[state->alternate_204].value_06;
        } else {
            value = state->records_DC[(s16)index].value_06;
        }

        if (state->value_64 == value) {
            return 1;
        } else {
            return 0;
        }
    }
    return 0;
}

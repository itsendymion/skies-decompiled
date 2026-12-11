typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCharacterBlendIntoMotionStateRecord {
    char pad_00[8];
    u32 flags_08;
    char pad_0C[0xC];
} BattleCharacterBlendIntoMotionStateRecord;

typedef struct BattleCharacterBlendIntoMotionSnapshot {
    void *field_00;
    void *field_04;
    f32 field_08;
    f32 field_0C;
} BattleCharacterBlendIntoMotionSnapshot;

typedef struct BattleCharacterBlendIntoMotionState {
    char pad_00[0x5C];
    u32 field_5C;
    void *field_60;
    char pad_64[4];
    f32 field_68;
    f32 field_6C;
    u32 field_70;
    u32 field_74;
    u32 field_78;
    f32 field_7C;
    f32 field_80;
    BattleCharacterBlendIntoMotionSnapshot snapshot_84;
    char pad_94[0x48];
    BattleCharacterBlendIntoMotionStateRecord *records_DC;
} BattleCharacterBlendIntoMotionState;

typedef struct BattleCharacterBlendIntoMotionMiddle {
    char pad_00[0x4C];
    BattleCharacterBlendIntoMotionState *state_4C;
} BattleCharacterBlendIntoMotionMiddle;

extern int battle_actor_find_record(BattleCharacterBlendIntoMotionMiddle *middle, int entry_id, int variant);
extern int battle_character_switch_motion(BattleCharacterBlendIntoMotionMiddle *middle, u16 index, f32 first,
                       f32 second, u32 flags, int entry_id, int variant);
extern f32 lbl_80348A74;
extern f32 lbl_80348A70;

int battle_character_blend_into_motion(BattleCharacterBlendIntoMotionMiddle *middle, u32 index, int entry_id, int variant,
                f32 first, f32 speed) {
    BattleCharacterBlendIntoMotionState *state = middle->state_4C;
    void *saved = 0;
    u32 flags = 0;
    s16 record_index;
    u16 selected_index;
    int result;

    state->field_74 = state->field_5C;
    state->field_7C = state->field_68;

    if (state->field_60 != 0) {
        saved = &state->snapshot_84;
        flags = 0x40000000;
        ((BattleCharacterBlendIntoMotionSnapshot *)saved)->field_00 = state->field_60;
        ((BattleCharacterBlendIntoMotionSnapshot *)saved)->field_08 = state->field_68;
    }

    record_index = (s16)battle_actor_find_record(middle, entry_id, variant);
    if ((state->records_DC[record_index].flags_08 & 0x00080000) != 0) {
        flags |= 0x00080000;
    }

    selected_index = (u16)index;
    result = battle_character_switch_motion(middle, selected_index, first, lbl_80348A74,
                         flags, entry_id, variant);
    if (result == 0) {
        return result;
    }

    {
        state->field_78 = state->field_5C;
        state->field_80 = first;

        if (state->field_60 != 0) {
            *(void **)((char *)saved + 4) = state->field_60;
            *(f32 *)((char *)saved + 0xC) = first;
        }

        state->field_68 = lbl_80348A70;
        state->field_6C = speed;
        state->field_70 = 0;
    }

    return result;
}

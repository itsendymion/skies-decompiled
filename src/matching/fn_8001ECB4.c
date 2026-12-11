typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleActorChooseRecordForMotionRecord {
    s16 kind_00;
    s16 type_02;
    u8 pad_04[8];
    s16 value_0C;
    u8 pad_0E[2];
    f32 weight_10;
    u8 pad_14[4];
} BattleActorChooseRecordForMotionRecord;

typedef struct BattleActorChooseRecordForMotionState {
    u8 pad_00[0x5C];
    void *owner_5C;
    u8 pad_60[4];
    s16 current_64;
    u8 pad_66[0x76];
    BattleActorChooseRecordForMotionRecord *records_DC;
    u8 pad_E0[0x10];
    u32 flags_F0;
    u8 pad_F4[0x110];
    s16 override_204;
} BattleActorChooseRecordForMotionState;

typedef struct BattleActorChooseRecordForMotionMiddle {
    u8 pad_00[0x4C];
    BattleActorChooseRecordForMotionState *state_4C;
} BattleActorChooseRecordForMotionMiddle;

typedef struct BattleActorChooseRecordForMotionObject {
    u8 pad_00[0x24];
    BattleActorChooseRecordForMotionMiddle *middle_24;
} BattleActorChooseRecordForMotionObject;

extern const f32 lbl_803482D0;

extern s32 battle_actor_state_allows_mode(BattleActorChooseRecordForMotionObject *object);
extern s16 battle_character_action_motion_id(BattleActorChooseRecordForMotionObject *object, s16 kind, s16 value);

static inline s16 fn_8001ECB4_find(BattleActorChooseRecordForMotionState *state, s16 kind, s16 value)
{
    BattleActorChooseRecordForMotionRecord *records;
    s16 i;

    records = state->records_DC;
    for (i = 0; records[i].type_02 != 3; i++) {
        if (state->records_DC[i].kind_00 == kind) {
            if (value >= 0) {
                if (state->records_DC[i].value_0C == value) {
                    return i;
                }
            } else {
                return i;
            }
        }
    }
    return -1;
}

s32 battle_actor_choose_record_for_motion(BattleActorChooseRecordForMotionObject *object, s16 kind, s16 *out, s16 value)
{
    BattleActorChooseRecordForMotionState *state;
    s16 index;
    s16 result;
    f32 weight;

    state = object->middle_24->state_4C;
    if (kind == 0x16) {
        kind = 0x15;
    }
    index = fn_8001ECB4_find(state, kind, value);
    if (index < 0) {
        return 0;
    }
    if (battle_actor_state_allows_mode(object) != 0) {
        return 0;
    }
    result = battle_character_action_motion_id(object, kind, value);
    if (state->owner_5C != 0 && state->current_64 == result) {
        return 0;
    }
    if (kind == 2 || kind == 7) {
        if (state->override_204 != 0) {
            index = state->override_204;
        }
    }
    weight = state->records_DC[index].weight_10;
    if (weight != lbl_803482D0 || (state->flags_F0 & 0x40000)) {
        *out = index;
        return 2;
    }
    return 1;
}

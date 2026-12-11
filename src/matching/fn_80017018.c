typedef signed short s16;
typedef unsigned char u8;
typedef float f32;

typedef struct BattleCharacterSetScaleFromRecordEntry {
    char pad_00[0x0E];
    s16 value_0E;
    char pad_10[0x08];
} BattleCharacterSetScaleFromRecordEntry;

typedef struct BattleCharacterSetScaleFromRecordState {
    char pad_00[0x02];
    s16 kind_02;
    char pad_04[0xD8];
    BattleCharacterSetScaleFromRecordEntry *table_DC;
} BattleCharacterSetScaleFromRecordState;

typedef struct BattleCharacterSetScaleFromRecordInner {
    char pad_00[0x34];
    f32 value_34;
    f32 value_38;
    f32 value_3C;
    char pad_40[0x0C];
    BattleCharacterSetScaleFromRecordState *state_4C;
} BattleCharacterSetScaleFromRecordInner;

typedef struct BattleCharacterSetScaleFromRecordObject {
    char pad_00[0x24];
    BattleCharacterSetScaleFromRecordInner *inner_24;
} BattleCharacterSetScaleFromRecordObject;

extern f32 lbl_80348250;
extern f32 lbl_80348274;
extern f32 lbl_80348278;

extern BattleCharacterSetScaleFromRecordObject *battle_character_find_by_id_or_first(u8 id);
extern s16 battle_actor_find_record_with_callback(BattleCharacterSetScaleFromRecordInner *inner, int arg1, int arg2, int arg3);
extern s16 battle_action_id_range_group(s16 value);

int battle_character_set_scale_from_record(u8 id) {
    BattleCharacterSetScaleFromRecordObject *object = battle_character_find_by_id_or_first(id);
    BattleCharacterSetScaleFromRecordInner *inner;
    BattleCharacterSetScaleFromRecordState *state;
    s16 index;
    s16 value;
    f32 result;

    if (object == 0) {
        return 0;
    }

    inner = object->inner_24;
    state = inner->state_4C;
    index = battle_actor_find_record_with_callback(inner, 1, -1, 1);
    if (index < 0) {
        return 0;
    }

    if (battle_action_id_range_group(state->kind_02) == 0xE9) {
        result = lbl_80348274;
        object->inner_24->value_34 = result;
        object->inner_24->value_38 = result;
        object->inner_24->value_3C = result;
        return 1;
    }

    value = state->table_DC[index].value_0E;
    if (value == 0) {
        return 0;
    }

    result = lbl_80348250 + lbl_80348278 * (f32)value;
    object->inner_24->value_34 = result;
    object->inner_24->value_38 = result;
    object->inner_24->value_3C = result;
    return 1;
}

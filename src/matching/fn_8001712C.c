typedef signed short s16;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn8001712CRecord {
    char pad_00[0x0E];
    s16 value_0E;
    f32 value_10;
    f32 value_14;
} Fn8001712CRecord;

typedef struct Fn8001712CState {
    u8 id;
    char pad_01[0xDB];
    Fn8001712CRecord *table_DC;
    char pad_E0[0x48];
    f32 field_128;
    f32 field_12C;
    f32 field_130;
    char pad_134[0x28];
    char field_15C[1];
} Fn8001712CState;

typedef struct Fn8001712CInner {
    char pad_00[0x4C];
    Fn8001712CState *state_4C;
} Fn8001712CInner;

typedef struct Fn8001712CObject {
    char pad_00[0x24];
    Fn8001712CInner *inner_24;
} Fn8001712CObject;

extern Fn8001712CObject *battle_character_find_by_id_or_first(u8 index);
extern s16 battle_actor_find_record_with_callback(Fn8001712CInner *inner, int arg1, int arg2, int arg3);

int battle_character_record_size(u8 index, f32 *output) {
    Fn8001712CObject *object = battle_character_find_by_id_or_first(index);
    Fn8001712CInner *inner;
    Fn8001712CState *state;
    s16 record_index;
    s16 value;
    f32 converted;

    if (object == 0) {
        return 0;
    }

    inner = object->inner_24;
    state = inner->state_4C;
    record_index = battle_actor_find_record_with_callback(inner, 0, -1, 1);
    if (record_index < 0) {
        return 0;
    }

    value = state->table_DC[record_index].value_0E;
    if (value == 0) {
        return 0;
    }

    converted = (f32)value;
    *output = converted * 15.0f * 0.25f;
    return 1;
}

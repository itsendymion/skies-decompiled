typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn8005CAF4Value {
    u8 pad_00[0x0C];
    s8 mode_0C;
    u8 pad_0D[0x1F];
    u8* flags_2C;
} Fn8005CAF4Value;

typedef struct Fn8005CAF4State {
    u8 pad_00[0x50];
    s32 flags_50;
    u8 pad_54[0x100];
    u8* flags_154;
} Fn8005CAF4State;

typedef struct Fn8005CAF4Owner {
    u8 pad_00[0x10];
    Fn8005CAF4Value* value_10;
    u8 pad_14[0x38];
    Fn8005CAF4State* state_4C;
} Fn8005CAF4Owner;

typedef struct Fn8005CAF4Object {
    u8 pad_00[0x24];
    Fn8005CAF4Owner* owner_24;
} Fn8005CAF4Object;

extern Fn8005CAF4Object* battle_character_find_by_id_or_first(s8 index);
extern s32 battle_name_classify_six_pairs(void* value);
extern s32 battle_state_flags_all_set_for_row(s32 index);
extern void ninja_node_arrays_hide_node(u8* left, u8* right, s16 index);
extern void sound_effect_play(s32 first, s32 second, s32 third);
extern void battle_state_flags_clear(void);

void battle_member_apply_model_records(s8 index) {
    Fn8005CAF4Object* object;
    Fn8005CAF4State* state;
    s32 mode;

    object = battle_character_find_by_id_or_first(index);
    state = object->owner_24->state_4C;
    mode = battle_name_classify_six_pairs(&object->owner_24->value_10->mode_0C);

    if ((s8)mode < 0) {
        return;
    }

    switch ((s8)mode) {
        default:
            return;
        case 0:
            if ((state->flags_50 & 0x8000) == 0 && battle_state_flags_all_set_for_row(0) != 0) {
                ninja_node_arrays_hide_node(object->owner_24->value_10->flags_2C,
                            state->flags_154, 0x50);
                state->flags_50 |= 0x8000;
                sound_effect_play(0, 3, 6);
                battle_state_flags_clear();
            }
    }
}

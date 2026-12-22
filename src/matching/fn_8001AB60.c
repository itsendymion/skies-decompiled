typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleEnemyCharacterTaskRecord {
    u8 pad_00[0x10];
    f32 value_10;
    f32 value_14;
} BattleEnemyCharacterTaskRecord;

typedef struct BattleEnemyCharacterTaskPath {
    u8 pad_00[0x30];
    void *resource_30;
} BattleEnemyCharacterTaskPath;

typedef union BattleEnemyCharacterTaskActorId {
    s8 signed_value;
    u8 unsigned_value;
} BattleEnemyCharacterTaskActorId;

typedef struct BattleEnemyCharacterTaskOwner {
    u8 pad_00[0x24];
    s16 *slot_24;
} BattleEnemyCharacterTaskOwner;

typedef struct BattleEnemyCharacterTaskState {
    BattleEnemyCharacterTaskActorId id_00;
    u8 pad_01;
    s16 animation_02;
    u8 pad_04[2];
    s16 mode_06;
    s16 submode_08;
    u8 pad_0A[8];
    s16 state_12;
    u8 pad_14[0x14];
    s8 bytes_28[10];
    u8 pad_32[0x1E];
    s32 flags_50;
    u8 pad_54[0x1C];
    s32 field_70;
    u8 pad_74[0x68];
    BattleEnemyCharacterTaskRecord *records_DC;
    u8 pad_E0[4];
    s16 animation_E4;
    s16 animation_E6;
    s16 animation_E8;
    u8 pad_EA[2];
    s32 flags_EC;
    s32 flags_F0;
    u8 pad_F4[4];
    f32 destination_F8[3];
    u8 pad_104[0x18];
    f32 coordinate_11C;
    f32 coordinate_120;
    f32 coordinate_124;
    f32 value_128;
    f32 value_12C;
    f32 value_130;
    s32 active_134;
    s16 timer_138;
    u8 pad_13A[0x22];
    u8 animation_data_15C[8];
    f32 timer_164;
    u8 pad_168[0x74];
    BattleEnemyCharacterTaskOwner *owner_1DC;
    u8 pad_1E0[0x10];
    s8 field_1F0;
    s8 field_1F1;
    u8 pad_1F2[0x1A];
    s16 action_20C;
    s16 argument_20E;
    s16 slot_210;
    s16 extra_212;
    u32 retry_214;
    u8 pad_218[0x80];
    u32 handle_298;
} BattleEnemyCharacterTaskState;

typedef struct BattleEnemyCharacterTaskInner {
    u8 pad_00[0x10];
    BattleEnemyCharacterTaskPath *path_10;
    u8 pad_14[8];
    f32 position_1C;
    u8 pad_20[4];
    f32 position_24;
    u8 pad_28[4];
    u32 field_2C;
    u8 pad_30[0x1C];
    BattleEnemyCharacterTaskState *state_4C;
} BattleEnemyCharacterTaskInner;

typedef struct BattleEnemyCharacterTaskObject {
    u8 pad_00[0x24];
    BattleEnemyCharacterTaskInner *inner_24;
} BattleEnemyCharacterTaskObject;



typedef struct BattleEnemyCharacterTaskPlacement {
    f32 x_00;
    f32 y_04;
    u32 word_08;
    u8 pad_0C[4];
} BattleEnemyCharacterTaskPlacement;

typedef struct BattleEnemyCharacterTaskBoard {
    u8 pad_00[0x1C];
    BattleEnemyCharacterTaskPlacement slots_1C[8];
} BattleEnemyCharacterTaskBoard;

typedef struct BattleEnemyCharacterTaskGlobal {
    u8 pad_00[0x6C];
    s32 flags_6C;
    u8 pad_70[0x7C];
    f32 scale_EC;
} BattleEnemyCharacterTaskGlobal;

extern BattleEnemyCharacterTaskGlobal battle_state;
extern BattleEnemyCharacterTaskBoard battle_setup;
extern u32 battle_debug_root;
extern const f32 lbl_80348288;
extern const f32 lbl_80348294;
extern const f32 lbl_803482C4;

extern void *battle_match_build_tree(void *resource);
extern s32 battle_match_list_predicate(void *resource, s32 a, s32 b, s32 c, s32 d, s32 e, u32 handle);
extern s16 battle_match_dispatch_list_nodes(BattleEnemyCharacterTaskObject *object, s32 action, s32 slot, void *resource, u32 handle);
extern void battle_match_dispatch_with_selectors(BattleEnemyCharacterTaskObject *object, s32 action, s32 slot, void *resource, s32 e, s32 f);
extern s8 battle_active_status_value(u8 id);
extern s8 battle_active_byte_value_normalised(u8 id);
extern void battle_character_set_scale_from_record(u8 id);
extern void battle_character_record_size(u8 id, void *destination);
extern void battle_character_draw_and_advance(BattleEnemyCharacterTaskObject *object, s16 animation, s32, s32, s16 value);
extern void battle_object_set_mode_from_record(BattleEnemyCharacterTaskObject *object);
extern void battle_actor_start_motion(BattleEnemyCharacterTaskObject *object, s16 value);
extern s8 battle_actor_choose_record_for_motion(BattleEnemyCharacterTaskObject *object, s32 action, s16 *output, s32 slot);
extern void battle_actor_face_origin(BattleEnemyCharacterTaskObject *object);
extern s16 battle_record_table_first_type0(BattleEnemyCharacterTaskRecord *records);
extern s16 battle_actor_find_record_with_callback(BattleEnemyCharacterTaskInner *inner, s32, s32, s32, BattleEnemyCharacterTaskRecord *record, f32 scale);
extern s8 battle_name_classify_six_pairs(u8 *value);
extern s32 battle_status_window_exists(s32 id);
extern void battle_status_window_create_or_reset(s32 id);
extern void battle_status_window_clear_activity(s32 id);
extern s8 battle_actor_request_voice_for_mode(BattleEnemyCharacterTaskObject *object, s16 action, s16 argument, s16 slot, s16 extra);
extern s32 battle_voice_is_ready(BattleEnemyCharacterTaskObject *object);
extern void battle_vector_copy(f32 *destination, f32 *source);
extern u32 battle_actor_pending_bit31_done(BattleEnemyCharacterTaskObject *object);
extern void battle_character_restart_looping_motion(BattleEnemyCharacterTaskObject *object);
extern void battle_character_start_action_motion(BattleEnemyCharacterTaskObject *object, s32 action, s32 slot);

void battle_enemy_character_task(BattleEnemyCharacterTaskObject *object)
{
    BattleEnemyCharacterTaskInner *inner;
    BattleEnemyCharacterTaskState *state;
    BattleEnemyCharacterTaskInner *current_inner;
    BattleEnemyCharacterTaskRecord *records;
    BattleEnemyCharacterTaskState *current_state;
    s16 result;
    void *resource;
    s32 i;
    s8 *bytes;
    s8 action;
    BattleEnemyCharacterTaskRecord *record;
    s16 record_index;
    f32 scale;
    f32 record_value;
    s16 output;
    s16 slot;

    inner = object->inner_24;
    state = inner->state_4C;
    resource = inner->path_10->resource_30;

    switch (state->state_12) {
    case 7:
        if ((battle_state.flags_6C & 0x40000) == 0) {
            state->state_12 = 3;
        }
        return;

    case 1:
        if ((battle_state.flags_6C & 0x400000) == 0) {
            state->flags_F0 |= 0x20;
            if (battle_actor_request_voice_for_mode(object, 0x1E, 0, -1, -1) == 1) {
                state->state_12 = 2;
                battle_state.flags_6C |= 0x800000;
            } else {
                state->state_12 = 3;
                state->flags_F0 &= ~0x20;
            }
        }
        return;

    case 2:
        if ((s8)battle_voice_is_ready(object) == 1) {
            state->state_12 = 3;
        }
        return;

    case 0:
        battle_object_set_mode_from_record(object);
        state->handle_298 = (u32)battle_match_build_tree(resource);
        if (battle_match_list_predicate(resource, 0x1E, 0, 0x57, 3, 2, state->handle_298) != 0) {
            state->timer_164 = lbl_80348288;
        }
        if (battle_match_list_predicate(resource, 0x1E, 0, 0x3B, 3, 2, state->handle_298) != 0) {
            battle_state.flags_6C |= 0x400000;
            state->state_12 = 1;
            return;
        }
        if (battle_match_list_predicate(resource, 0x1E, 0, 0x58, 3, 2, state->handle_298) != 0) {
            battle_state.flags_6C |= 0x40000;
            state->state_12 = 7;
            return;
        }
        state->state_12 = 3;
        /* fall through */
    case 3:
        if (state->owner_1DC != 0) {
            slot = *state->owner_1DC->slot_24;
            inner->position_1C = battle_setup.slots_1C[slot].x_00;
            inner->position_24 = battle_setup.slots_1C[slot].y_04;
        }
        battle_vector_copy(&inner->position_1C, state->destination_F8);
        bytes = (s8 *)state;
        for (i = 0; (s8)i < 10; i += 5) {
            bytes[(s8)i + 0x28] = -1;
            bytes[(s8)(i + 1) + 0x28] = -1;
            bytes[(s8)(i + 2) + 0x28] = -1;
            bytes[(s8)(i + 3) + 0x28] = -1;
            bytes[(s8)(i + 4) + 0x28] = -1;
        }
        if (state->owner_1DC != 0) {
            inner->field_2C = battle_setup.slots_1C[state->id_00.signed_value].word_08;
        }
        battle_character_restart_looping_motion(object);
        if (battle_name_classify_six_pairs((u8 *)object->inner_24->path_10 + 0xC) < 0) {
            battle_match_dispatch_list_nodes(object, 1, -1, resource, state->handle_298);
            result = battle_match_dispatch_list_nodes(object, 0x1E, 0, resource, state->handle_298);
        } else {
            result = 0;
            if (state->handle_298 != 0) {
                battle_match_dispatch_list_nodes(object, 1, -1, resource, state->handle_298);
            } else {
                battle_match_dispatch_with_selectors(object, 1, -1, resource, 0, 1);
            }
        }
        current_inner = object->inner_24;
        current_state = current_inner->state_4C;
        records = current_state->records_DC;
        record_index = battle_record_table_first_type0(records);
        record = (BattleEnemyCharacterTaskRecord *)((u8 *)records + record_index * 0x18);
        current_state->value_128 = record->value_14;
        scale = battle_state.scale_EC;
        current_state->value_12C = scale * record->value_10;
        record = records + battle_actor_find_record_with_callback(current_inner, 1, -1, 1, record, scale);
        record_value = record->value_10;
        if (record_value != lbl_80348294) {
            current_state->value_130 = battle_state.scale_EC * record_value;
        } else {
            current_state->value_130 = current_state->value_12C;
        }
        battle_character_record_size(current_state->id_00.unsigned_value, current_state->animation_data_15C);
        battle_character_set_scale_from_record(current_state->id_00.unsigned_value);
        if (battle_status_window_exists(state->id_00.signed_value) == 0) {
            battle_status_window_create_or_reset(state->id_00.signed_value);
        }
        battle_status_window_clear_activity(state->id_00.signed_value);
        state->flags_F0 |= 0x10000000;
        if (battle_debug_root != 0) {
            state->state_12 = 6;
            break;
        }
        if (result == 0) {
            battle_character_start_action_motion(object, 2, -1);
            state->state_12 = 5;
            state->flags_F0 |= 0x80000000;
            state->timer_164 = lbl_80348288;
        } else {
            state->flags_F0 |= 0x10000000;
            state->state_12 = 6;
            state->flags_F0 |= 0x80000000;
            state->timer_164 = lbl_80348294;
            if (battle_match_list_predicate(resource, 0x1E, 0, 0x57, 3, 2, state->handle_298) != 0) {
                state->timer_164 = lbl_80348288;
            }
            battle_state.flags_6C |= 0x800000;
            state->flags_EC |= 0x10;
        }
        state->field_1F0 = battle_active_byte_value_normalised(state->id_00.unsigned_value);
        state->field_1F1 = battle_active_status_value(state->id_00.unsigned_value);
        /* fall through */
    case 5:
        state->timer_164 += lbl_803482C4;
        if (state->timer_164 >= 0.0f) {
            state->timer_164 = 0.0f;
            state->flags_F0 &= 0x7FFFFFFF;
            action = battle_actor_choose_record_for_motion(object, 1, &output, -1);
            switch (action) {
            case 2:
                battle_actor_start_motion(object, output);
                state->state_12 = 4;
                break;
            default:
            case 1:
                battle_character_restart_looping_motion(object);
                /* fall through */
            case 0:
                state->state_12 = 6;
                break;
            }
        }
        break;

    case 4:
        if ((s32)battle_actor_pending_bit31_done(object) != 0) {
            battle_character_restart_looping_motion(object);
            state->state_12 = 6;
        }
        break;

    case 8:
        break;

    case 6:
        if (state->field_70 != 0) {
            if (state->flags_EC & 0x10) {
                battle_state.flags_6C &= 0xFF7FFFFF;
                state->flags_EC &= ~0x10;
            }
            state->active_134 = 1;
            state->flags_50 |= 0x08000000;
        }
        break;
    }

    battle_actor_face_origin(object);
    switch (state->state_12) {
    case 5:
        battle_character_draw_and_advance(object, state->animation_E6, 0, 0, state->animation_02);
        break;
    default:
        battle_character_draw_and_advance(object, state->animation_E4, 0, 0, state->animation_02);
        break;
    }
}

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattlePartyCharacterTaskRecord {
    u8 pad_00[0x10];
    f32 value_10;
    f32 value_14;
} BattlePartyCharacterTaskRecord;

typedef struct BattlePartyCharacterTaskPath {
    u8 pad_00[0x30];
    void *resource_30;
} BattlePartyCharacterTaskPath;

typedef union BattlePartyCharacterTaskActorId {
    s8 signed_value;
    u8 unsigned_value;
} BattlePartyCharacterTaskActorId;

typedef struct BattlePartyCharacterTaskState {
    BattlePartyCharacterTaskActorId id_00;
    u8 pad_01;
    s16 animation_02;
    u8 pad_04[2];
    s16 mode_06;
    s16 submode_08;
    u8 pad_0A[8];
    s16 state_12;
    u8 pad_14[0x3C];
    s32 flags_50;
    u8 pad_54[0x88];
    BattlePartyCharacterTaskRecord *records_DC;
    u8 pad_E0[4];
    s16 animation_E4;
    s16 animation_E6;
    s16 animation_E8;
    u8 pad_EA[2];
    s32 flags_EC;
    s32 flags_F0;
    u8 pad_F4[0x28];
    f32 coordinate_11C;
    f32 coordinate_120;
    f32 coordinate_124;
    f32 value_128;
    f32 value_12C;
    f32 value_130;
    s32 active_134;
    s16 timer_138;
    u8 pad_13A[0x22];
    u8 animation_data_15C[0xB0];
    s16 action_20C;
    s16 argument_20E;
    s16 slot_210;
    s16 extra_212;
    u32 retry_214;
    u8 pad_218[0x80];
    u32 handle_298;
} BattlePartyCharacterTaskState;

typedef struct BattlePartyCharacterTaskInner {
    u8 pad_00[0x10];
    BattlePartyCharacterTaskPath *path_10;
    u8 pad_14[0x18];
    s32 field_2C;
    u8 pad_30[0x18];
    void *field_48;
    BattlePartyCharacterTaskState *state_4C;
} BattlePartyCharacterTaskInner;

typedef struct BattlePartyCharacterTaskObject {
    u8 pad_00[0x24];
    BattlePartyCharacterTaskInner *inner_24;
} BattlePartyCharacterTaskObject;

typedef struct BattlePartyCharacterTaskGlobal {
    u8 pad_00[0x0C];
    u32 field_0C;
    u32 field_10;
    u8 pad_14[0xD8];
    f32 scale_EC;
    u8 pad_F0[0x94];
    u32 field_184;
} BattlePartyCharacterTaskGlobal;

extern BattlePartyCharacterTaskGlobal battle_state;
extern s16 battle_slot_wait_bits;
extern f32 lbl_80348294;

extern s16 battle_action_id_range_group(s16 animation);
extern void battle_match_dispatch_list_nodes(BattlePartyCharacterTaskObject *object, s32 action, s32 slot, u32 resource, u32 handle);
extern s32 battle_slot_status_bits(u8 id, s32 mask);
extern s32 battle_input_selected_object_ready(BattlePartyCharacterTaskState *state);
extern s32 record_present_and_above_one(void *value);
extern void battle_character_set_scale_from_record(u8 id);
extern void battle_character_record_size(u8 id, void *destination);
extern void battle_character_draw_and_advance(BattlePartyCharacterTaskObject *object, s16 animation, s32, s32, s16 value);
extern s32 battle_actor_state_allows_mode(BattlePartyCharacterTaskObject *object);
extern void battle_actor_clear_pending_action_bits(BattlePartyCharacterTaskObject *object);
extern void battle_actor_react_to_hit(BattlePartyCharacterTaskObject *object);
extern void battle_character_record_history_value(BattlePartyCharacterTaskState *state);
extern void battle_record_apply_entry_30007(BattlePartyCharacterTaskObject *object, s32 mode, u32 value);
extern s8 battle_actor_move_finished(BattlePartyCharacterTaskObject *object);
extern void battle_actor_start_motion(BattlePartyCharacterTaskObject *object, s16 value);
extern s8 battle_actor_choose_record_for_motion(BattlePartyCharacterTaskObject *object, s32 action, s16 *output, s32 slot);
extern s32 battle_actor_turn_toward_target(BattlePartyCharacterTaskObject *object);
extern s16 battle_record_table_first_type0(BattlePartyCharacterTaskRecord *records);
extern s16 battle_actor_find_record_with_callback(BattlePartyCharacterTaskInner *inner, s32, s32, s32, BattlePartyCharacterTaskRecord *record, f32 scale);
extern void battle_actor_resolve_queued_actions_second(BattlePartyCharacterTaskObject *object);
extern void battle_active_state_event_publish(BattlePartyCharacterTaskObject *object);
extern s32 battle_actor_pending_bit31_done(BattlePartyCharacterTaskObject *object);
extern void battle_character_restart_looping_motion(BattlePartyCharacterTaskObject *object);
extern void battle_character_start_action_motion(BattlePartyCharacterTaskObject *object, s32 action, s32 slot);

void battle_party_character_task(BattlePartyCharacterTaskObject *object)
{
    BattlePartyCharacterTaskInner *inner;
    BattlePartyCharacterTaskState *state;
    BattlePartyCharacterTaskInner *current_inner;
    BattlePartyCharacterTaskRecord *records;
    BattlePartyCharacterTaskState *current_state;
    BattlePartyCharacterTaskRecord *record;
    s16 record_index;
    f32 scale;
    f32 record_value;
    s16 saved;
    s8 result;
    s16 output;

    inner = object->inner_24;
    state = inner->state_4C;
    state->flags_F0 |= 0x80000;

    switch (state->state_12) {
    case 0:
        state->flags_EC &= ~0x10;
        state->flags_EC &= ~0x100000;
        state->timer_138 = 0;
        if (battle_actor_turn_toward_target(object) != 0) {
            state->flags_F0 |= 0x400;
            state->flags_F0 &= ~0x200;
        } else {
            state->flags_F0 &= ~0x400;
        }
        current_inner = object->inner_24;
        current_state = current_inner->state_4C;
        records = current_state->records_DC;
        record_index = battle_record_table_first_type0(records);
        record = (BattlePartyCharacterTaskRecord *)((u8 *)records + record_index * 0x18);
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
        battle_actor_react_to_hit(object);
        battle_record_apply_entry_30007(object, 0, battle_state.field_0C);
        state->state_12 = 3;
        /* fall through */
    case 3:
        state->flags_F0 &= ~0x80000;
        if (state->timer_138 == 0) {
            battle_active_state_event_publish(object);
            state->state_12 = 1;
            if (state->flags_F0 & 0x800) {
                state->state_12 = 11;
            } else if (battle_slot_status_bits(state->id_00.unsigned_value, 0x10) != 0) {
                state->state_12 = 4;
            } else if (state->flags_EC & 0x20) {
                state->state_12 = 4;
                if (battle_actor_state_allows_mode(object) != 0) {
                    battle_match_dispatch_list_nodes(object, 0x1E, 0x29, battle_state.field_10, battle_state.field_184);
                }
            } else if (state->flags_EC & 0x40) {
                battle_character_start_action_motion(object, 0xC, -1);
                if (record_present_and_above_one(inner->field_48) != 0) {
                    battle_match_dispatch_list_nodes(object, 0xC, -1, (u32)object->inner_24->path_10->resource_30, state->handle_298);
                }
            } else if (state->flags_F0 & 0x04000000) {
                battle_character_start_action_motion(object, 0xB, -1);
                if (record_present_and_above_one(inner->field_48) != 0) {
                    battle_match_dispatch_list_nodes(object, 0xB, -1, (u32)object->inner_24->path_10->resource_30, state->handle_298);
                }
            } else {
                state->flags_F0 |= 0x80000;
                battle_character_restart_looping_motion(object);
                state->flags_F0 &= ~0x80000;
                if (record_present_and_above_one(inner->field_48) != 0 || battle_action_id_range_group(state->animation_02) == 0xE9) {
                    switch (state->mode_06) {
                    case 0xB:
                        battle_match_dispatch_list_nodes(object, 0xB, -1, (u32)object->inner_24->path_10->resource_30, state->handle_298);
                        break;
                    default:
                        battle_match_dispatch_list_nodes(object, 0x20, -1, (u32)object->inner_24->path_10->resource_30, state->handle_298);
                        break;
                    }
                }
                state->animation_E6 = state->animation_E4;
            }
            state->timer_138 = 0;
            battle_record_apply_entry_30007(object, 1, battle_state.field_0C);
            battle_actor_resolve_queued_actions_second(object);
        } else {
            state->timer_138--;
        }
        break;

    case 1:
        state->flags_F0 &= ~0x80000;
        saved = state->animation_E4;
        state->animation_E4 = state->animation_E6;
        result = battle_actor_move_finished(object);
        state->animation_E4 = saved;
        if (state->flags_F0 & 0x20000) {
            if (result != 0) {
                state->state_12 = 8;
            }
        } else {
            switch (result) {
            case 2:
                battle_actor_choose_record_for_motion(object, 2, &output, -1);
                state->flags_F0 &= ~0x80000;
                battle_character_start_action_motion(object, 2, -1);
                state->flags_F0 |= 0x80000;
                state->state_12 = 4;
                break;
            case 1:
                state->state_12 = 9;
                break;
            }
        }
        break;

    case 9:
        if (battle_actor_choose_record_for_motion(object, 2, &output, -1) != 0) {
            battle_actor_start_motion(object, output);
            state->state_12 = 10;
        } else {
            state->state_12 = 11;
        }
        break;

    case 10:
        if (battle_actor_pending_bit31_done(object) != 0) {
            state->flags_F0 &= ~0x80000;
            battle_character_start_action_motion(object, 2, -1);
            state->flags_F0 |= 0x80000;
            state->state_12 = 2;
        }
        break;

    case 4:
        if (state->timer_138 == 0) {
            state->state_12 = 2;
        } else {
            state->timer_138--;
        }
        break;

    case 2:
        if (battle_input_selected_object_ready(state) != 0) {
            if ((state->flags_EC & 0x40000000) == 0) {
                battle_character_record_history_value(state);
                if (state->flags_F0 & 0x04000000) {
                    state->flags_F0 |= 1;
                    battle_slot_wait_bits |= 1 << state->id_00.signed_value;
                }
            }
            state->active_134 = 1;
            battle_actor_clear_pending_action_bits(object);
            state->state_12 = 6;
        }
        break;

    case 8:
    case 11:
        if (battle_input_selected_object_ready(state) != 0) {
            if ((state->flags_EC & 0x40000000) == 0) {
                battle_character_record_history_value(state);
                if (state->flags_F0 & 0x04000000) {
                    battle_slot_wait_bits |= 1 << state->id_00.signed_value;
                    state->flags_F0 |= 1;
                }
            }
            state->active_134 = 1;
            battle_actor_clear_pending_action_bits(object);
            state->state_12 = 5;
        }
        break;
    }

    switch (state->state_12) {
    default:
        if (state->animation_E4 != state->animation_E6) {
            battle_character_draw_and_advance(object, state->animation_E6, 0, 0, state->animation_02);
        } else {
            battle_character_draw_and_advance(object, state->animation_E4, 0, 0, state->animation_02);
        }
        break;
    case 2:
    case 4:
    case 6:
        battle_character_draw_and_advance(object, state->animation_E6, 0, 0, state->animation_02);
        break;
    }

    if (state->state_12 >= 7 || state->state_12 < 5) {
        state->flags_F0 |= 0x80000;
    } else {
        state->flags_F0 &= ~0x80000;
    }
}

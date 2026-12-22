typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattlePartyCharacterActingTaskRecord {
    u8 pad_00[0x10];
    f32 value_10;
    f32 value_14;
} BattlePartyCharacterActingTaskRecord;

typedef struct BattlePartyCharacterActingTaskPath {
    u8 pad_00[0x30];
    void *resource_30;
} BattlePartyCharacterActingTaskPath;

typedef union BattlePartyCharacterActingTaskActorId {
    s8 signed_value;
    u8 unsigned_value;
} BattlePartyCharacterActingTaskActorId;

typedef struct BattlePartyCharacterActingTaskState {
    BattlePartyCharacterActingTaskActorId id_00;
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
    BattlePartyCharacterActingTaskRecord *records_DC;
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
} BattlePartyCharacterActingTaskState;

typedef struct BattlePartyCharacterActingTaskInner {
    u8 pad_00[0x10];
    BattlePartyCharacterActingTaskPath *path_10;
    u8 pad_14[0x18];
    s32 field_2C;
    u8 pad_30[0x1C];
    BattlePartyCharacterActingTaskState *state_4C;
} BattlePartyCharacterActingTaskInner;

typedef struct BattlePartyCharacterActingTaskObject {
    u8 pad_00[0x24];
    BattlePartyCharacterActingTaskInner *inner_24;
} BattlePartyCharacterActingTaskObject;

typedef struct BattlePartyCharacterActingTaskGlobal {
    u8 pad_00[0x68];
    u32 field_68;
    u8 pad_6C[0x80];
    f32 scale_EC;
} BattlePartyCharacterActingTaskGlobal;

extern u8 battle_state[];
extern s32 battle_win_music;
extern u32 battle_debug_root;
extern f32 lbl_80348294;
extern f32 lbl_803482C0;

extern s8 battle_mode_result_code(void);
extern s32 battle_slot_status_bits(u8 id, s32 mask);
extern s32 battle_test_action_modes_in_mode7(BattlePartyCharacterActingTaskObject *object);
extern void battle_character_swap_texture(BattlePartyCharacterActingTaskObject *object, s32 value);
extern void battle_character_set_scale_from_record(u8 id);
extern void battle_character_record_size(u8 id, void *destination);
extern void battle_character_draw_and_advance(BattlePartyCharacterActingTaskObject *object, s16 animation, s32, s32,
                       s16 value);
extern s32 battle_character_is_acting(s32 id, BattlePartyCharacterActingTaskObject *object);
extern s32 battle_actor_state_allows_mode(BattlePartyCharacterActingTaskObject *object);
extern void battle_actor_route_dispatch(BattlePartyCharacterActingTaskObject *object);
extern void battle_character_record_history_value(BattlePartyCharacterActingTaskState *state);
extern s16 battle_record_find_entry_30032(BattlePartyCharacterActingTaskObject *object, void *resource);
extern s8 battle_actor_move_finished(BattlePartyCharacterActingTaskObject *object);
extern s32 battle_object_state_in_set_4_5_8_15_24(BattlePartyCharacterActingTaskState *state);
extern void battle_actor_start_motion(BattlePartyCharacterActingTaskObject *object, s16 value);
extern s8 battle_actor_choose_record_for_motion(BattlePartyCharacterActingTaskObject *object, s32 action, s16 *output,
                     s32 slot);
extern s32 battle_actor_turn_toward_target(BattlePartyCharacterActingTaskObject *object);
extern void battle_actor_face_origin(BattlePartyCharacterActingTaskObject *object);
extern s16 battle_record_table_first_type0(BattlePartyCharacterActingTaskRecord *records);
extern s16 battle_actor_find_record_with_callback(BattlePartyCharacterActingTaskInner *inner, s32, s32, s32,
                       BattlePartyCharacterActingTaskRecord *record, f32 scale);
extern void battle_actor_restore_pending_and_advance(BattlePartyCharacterActingTaskObject *object);
extern s32 battle_mode_is_not_7(void);
extern void battle_stream_stop_actor(BattlePartyCharacterActingTaskObject *object);
extern s8 battle_actor_request_voice_for_mode(BattlePartyCharacterActingTaskObject *object, s16 action, s16 argument,
                     s16 slot, s16 extra);
extern s8 battle_voice_is_ready(BattlePartyCharacterActingTaskObject *object);
extern s32 battle_character_start_read_ahead(BattlePartyCharacterActingTaskObject *object);
extern s32 float_step_toward_limit(f32 *coordinate, f32 y, f32 z);
extern s32 battle_registry_resources_loaded(void);
extern s32 battle_actor_pending_bit31_done(BattlePartyCharacterActingTaskObject *object);
extern void battle_character_restart_looping_motion(BattlePartyCharacterActingTaskObject *object);
extern void battle_character_start_action_motion(BattlePartyCharacterActingTaskObject *object, s32 action, s32 slot);
extern void sound_request_stop_by_id(s32 value);
extern s32 music_queue_request(s32, s32, s32);

void battle_party_character_acting_task(BattlePartyCharacterActingTaskObject *object)
{
    BattlePartyCharacterActingTaskState *state;
    BattlePartyCharacterActingTaskRecord *records;
    BattlePartyCharacterActingTaskState *current_state;
    BattlePartyCharacterActingTaskInner *inner;
    BattlePartyCharacterActingTaskInner *current_inner;
    BattlePartyCharacterActingTaskRecord *record;
    s32 eligible;
    s16 output;
    s16 record_index;
    s32 can_advance;
    s8 result;
    f32 scale;
    f32 record_value;

    inner = object->inner_24;
    state = inner->state_4C;
    eligible = battle_character_is_acting(state->id_00.signed_value, object);

    switch (state->state_12) {
    case 16:
        if (battle_registry_resources_loaded() != 0) {
            if (battle_actor_request_voice_for_mode(object, state->action_20C, state->argument_20E,
                            state->slot_210, state->extra_212) != -1) {
                state->state_12 = 2;
            } else {
                state->retry_214++;
                if (state->retry_214 > 90) {
                    state->state_12 = 2;
                }
            }
        }
        break;

    case 0:
        state->flags_EC &= ~0x10;
        state->flags_F0 &= ~0x10000040;
        state->flags_F0 &= ~0x10;
        state->state_12 = 1;
        /* fall through */
    case 1:
        if (eligible != 0 &&
            ((BattlePartyCharacterActingTaskGlobal *)battle_state)->field_68 == 0) {
            if (battle_registry_resources_loaded() != 0) {
                if (battle_character_start_read_ahead(object) != 0) {
                    state->state_12 = 16;
                } else if (battle_actor_request_voice_for_mode(object, state->action_20C,
                                      state->argument_20E, state->slot_210,
                                      state->extra_212) != -1) {
                    state->state_12 = 2;
                } else {
                    state->retry_214++;
                    if (state->retry_214 > 90) {
                        state->state_12 = 2;
                    }
                }

                if (battle_test_action_modes_in_mode7(object) != 0 && state->state_12 == 2) {
                    sound_request_stop_by_id(1);
                    battle_win_music = music_queue_request(0, 1, 18);
                }
            }
        } else {
            if (battle_mode_is_not_7() == 0) {
                break;
            }
            state->state_12 = 2;
        }

        if (battle_debug_root != 0) {
            can_advance = 0;
        } else {
            switch (state->mode_06) {
            case 2:
            case 7:
                can_advance = 0;
                break;
            default:
                can_advance = 1;
                break;
            }
        }
        if (can_advance != 0) {
            break;
        }
        /* fall through */
    case 2:
        state->retry_214 = 0;
        if (battle_voice_is_ready(object) == 0) {
            break;
        }
        state->state_12 = 3;
        /* fall through */
    case 3:
        if ((state->flags_F0 & 0x02000000) == 0) {
            s8 action_state;

            current_inner = object->inner_24;
            current_state = current_inner->state_4C;
            records = current_state->records_DC;
            record_index = battle_record_table_first_type0(records);
            record = (BattlePartyCharacterActingTaskRecord *)((u8 *)records + record_index * 0x18);
            current_state->value_128 = record->value_14;
            scale = ((BattlePartyCharacterActingTaskGlobal *)battle_state)->scale_EC;
            current_state->value_12C = scale * record->value_10;
            record = records +
                     battle_actor_find_record_with_callback(current_inner, 1, -1, 1, record, scale);
            record_value = record->value_10;
            if (record_value != lbl_80348294) {
                current_state->value_130 =
                    ((BattlePartyCharacterActingTaskGlobal *)battle_state)->scale_EC * record_value;
            } else {
                current_state->value_130 = current_state->value_12C;
            }
            battle_character_record_size(current_state->id_00.unsigned_value,
                        current_state->animation_data_15C);
            battle_character_set_scale_from_record(current_state->id_00.unsigned_value);

            if (state->flags_F0 & 0x800) {
                action_state = 1;
            } else if (battle_slot_status_bits(state->id_00.unsigned_value, 0x400) != 0 &&
                       (state->flags_EC & 8)) {
                action_state = 2;
            } else {
                action_state = 0;
            }

            if (action_state != 0) {
                state->state_12 = 8;
            } else if (battle_actor_turn_toward_target(object) != 0) {
                battle_character_swap_texture(object, 0);
                result = battle_actor_choose_record_for_motion(object, 3, &output, -1);
                switch (result) {
                case 2:
                    battle_actor_start_motion(object, output);
                    state->state_12 = 5;
                    break;
                case 1:
                    battle_character_start_action_motion(object, 3, -1);
                    /* fall through */
                default:
                    state->state_12 = 4;
                    break;
                }
                state->flags_F0 |= 0x400;
                state->flags_F0 &= ~0x200;
            } else {
                state->flags_F0 &= ~0x400;
                result = battle_actor_choose_record_for_motion(object, state->mode_06, &output,
                                     state->submode_08);
                switch (result) {
                case 2:
                    battle_actor_start_motion(object, output);
                    state->state_12 = 6;
                    break;
                default:
                case 1:
                    battle_character_restart_looping_motion(object);
                    /* fall through */
                case 0:
                    state->state_12 = 8;
                    break;
                }
            }

            if (state->state_12 != 3) {
                state->flags_F0 |= 0x40;
            }
        }
        break;

    case 5:
        if (battle_actor_pending_bit31_done(object) != 0) {
            battle_character_start_action_motion(object, 3, -1);
            state->state_12 = 4;
        }
        break;

    case 4:
        if (float_step_toward_limit(&state->coordinate_11C, state->coordinate_120,
                        state->coordinate_124) != 0) {
            inner->field_2C = (s32)(lbl_803482C0 * state->coordinate_120);
            result = battle_actor_choose_record_for_motion(object, state->mode_06, &output,
                                 state->submode_08);
            switch (result) {
            case 2:
                battle_actor_start_motion(object, output);
                state->state_12 = 6;
                break;
            case 1:
                battle_character_restart_looping_motion(object);
                /* fall through */
            default:
                state->state_12 = 8;
                break;
            }
        } else {
            inner->field_2C = (s32)(lbl_803482C0 * state->coordinate_11C);
        }
        break;

    case 6:
        if (battle_actor_pending_bit31_done(object) != 0) {
            battle_character_restart_looping_motion(object);
            state->state_12 = 8;
        }
        break;

    case 8:
        state->timer_138 =
            battle_record_find_entry_30032(object, object->inner_24->path_10->resource_30);
        state->state_12 = 9;
        /* fall through */
    case 9:
        if (state->timer_138 != 0) {
            state->timer_138--;
            break;
        }
        state->state_12 = 10;
        /* fall through */
    case 10:
        state->flags_F0 |= 0x10000000;
        state->state_12 = 11;
        battle_actor_route_dispatch(object);
        battle_character_swap_texture(object, -1);
        if (battle_actor_state_allows_mode(object) != 0) {
            break;
        }
        /* fall through */
    case 11:
    {
        s8 movement_result;
        s8 action_state;

        movement_result = battle_actor_move_finished(object);
        if (state->flags_F0 & 0x800) {
            action_state = 1;
        } else if (battle_slot_status_bits(state->id_00.unsigned_value, 0x400) != 0 &&
                   (state->flags_EC & 8)) {
            action_state = 2;
        } else {
            action_state = 0;
        }
        if (action_state != 0 && movement_result == 2) {
            movement_result = 1;
        }

        switch (movement_result) {
        case 2:
            if (state->flags_F0 & 0x40000) {
                state->state_12 = 17;
            } else if (battle_mode_result_code() != 5) {
                result = battle_actor_choose_record_for_motion(object, 2, &output, -1);
                switch (result) {
                case 1:
                case 2:
                    battle_character_start_action_motion(object, 2, -1);
                    state->state_12 = 12;
                    break;
                default:
                    state->state_12 = 17;
                    break;
                }
            } else {
                state->state_12 = 17;
            }
            break;
        case 1:
            state->state_12 = 17;
            break;
        default:
            break;
        }
        break;
    }

    case 12:
    case 17:
        if ((state->flags_EC & 0x80000) == 0) {
            battle_actor_restore_pending_and_advance(object);
        } else {
            state->flags_EC &= ~0x80000;
        }

        if ((state->flags_EC & 0x40000) == 0) {
            if ((state->flags_EC & 0x40000000) == 0) {
                battle_character_record_history_value(state);
                state->flags_F0 |= 0x10;
            } else {
                state->flags_F0 |= 0x10;
            }

            if (battle_mode_result_code() != 5) {
                state->active_134 = 1;
                if (battle_object_state_in_set_4_5_8_15_24(state) != 0) {
                    if (state->state_12 == 12) {
                        state->state_12 = 14;
                    } else {
                        state->state_12 = 15;
                    }
                } else {
                    state->state_12 = 13;
                }
            } else {
                state->state_12 = 13;
            }
        } else {
            state->flags_EC |= 0x10;
            state->state_12 = 15;
        }
        battle_stream_stop_actor(object);
        if (state->state_12 != 15) {
            break;
        }
        /* fall through */
    case 15:
        if (battle_actor_choose_record_for_motion(object, 2, &output, -1) != 0) {
            battle_actor_start_motion(object, output);
            state->state_12 = 7;
        } else {
            state->state_12 = 14;
        }
        break;

    case 7:
        if (battle_actor_pending_bit31_done(object) != 0) {
            battle_character_start_action_motion(object, 2, -1);
            state->state_12 = 14;
        }
        break;

    case 13:
    case 14:
        state->flags_EC |= 0x20000;
        if (state->flags_50 & 0x100000) {
            state->flags_50 &= ~0x100000;
            state->state_12 = 11;
        }
        break;
    }

    switch (state->state_12) {
    case 11:
        battle_actor_face_origin(object);
        break;
    default:
        break;
    }

    switch (state->state_12) {
    case 1:
        battle_character_draw_and_advance(object, state->animation_E8, 0, 0,
                    state->animation_02);
        break;
    default:
        if (state->flags_EC & 1) {
            battle_character_draw_and_advance(object, state->animation_E6, 0, 0,
                        state->animation_02);
        } else {
            battle_character_draw_and_advance(object, state->animation_E4, 0, 0,
                        state->animation_02);
        }
        break;
    case 4:
    case 12:
    case 14:
        battle_character_draw_and_advance(object, state->animation_E6, 0, 0,
                    state->animation_02);
        break;
    }
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleActorArrivalDeparturePhasesState {
    s8 field_00;
    u8 pad_01[0x1];
    s16 field_02;
    u8 pad_04[0x2];
    s16 field_06;
    s16 field_08;
    u8 pad_0A[0x8];
    s16 field_12;
    u8 pad_14[0x3C];
    u32 flags_50;
    u8 pad_54[0x1C];
    s32 field_70;
    u8 pad_74[0x70];
    s16 field_E4;
    s16 field_E6;
    u8 pad_E8[0x4];
    u32 flags_EC;
    u32 flags_F0;
    u8 pad_F4[0x40];
    s32 field_134;
    s16 field_138;
    u8 pad_13A[0xA2];
    u32 field_1DC;
    u8 pad_1E0[0x18];
    s16 field_1F8;
    u8 pad_1FA[0x9E];
    void *field_298;
} BattleActorArrivalDeparturePhasesState;

typedef struct BattleActorArrivalDeparturePhasesModel {
    u8 pad_00[0xC];
    char field_0C[0x24];
    void *field_30;
} BattleActorArrivalDeparturePhasesModel;

typedef struct BattleActorArrivalDeparturePhasesInner {
    u8 pad_00[0x10];
    BattleActorArrivalDeparturePhasesModel *model_10;
    u8 pad_14[0x38];
    BattleActorArrivalDeparturePhasesState *state_4C;
} BattleActorArrivalDeparturePhasesInner;

typedef struct BattleActorArrivalDeparturePhasesObject {
    u8 pad_00[0x24];
    BattleActorArrivalDeparturePhasesInner *inner_24;
} BattleActorArrivalDeparturePhasesObject;

typedef struct BattleActorArrivalDeparturePhasesGlobal {
    u8 pad_00[0xC];
    void *field_0C;
    u8 pad_10[0x4];
    s8 cells_14[9][9];
    u8 pad_65[0x11B];
    void *field_180;
} BattleActorArrivalDeparturePhasesGlobal;

extern BattleActorArrivalDeparturePhasesGlobal battle_state;
extern s16 battle_slot_wait_bits;
extern void *battle_debug_root;

extern s32 battle_character_is_acting(s32 id, BattleActorArrivalDeparturePhasesObject *object);
extern s8 battle_voice_is_ready(BattleActorArrivalDeparturePhasesObject *object);
extern s32 battle_registry_resources_loaded(void);
extern s32 battle_match_list_predicate(void *path, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6);
extern s8 battle_actor_request_voice_for_mode(BattleActorArrivalDeparturePhasesObject *object, s16 action, s16 argument, s16 slot, s16 extra);
extern s32 battle_actor_choose_record_for_motion(BattleActorArrivalDeparturePhasesObject *object, s16 first, s16 *output, s16 second);
extern void battle_actor_start_motion(BattleActorArrivalDeparturePhasesObject *object, s16 value);
extern s32 battle_character_start_action_motion(BattleActorArrivalDeparturePhasesObject *object, s16 action, s16 slot);
extern s32 battle_character_restart_looping_motion(BattleActorArrivalDeparturePhasesObject *object);
extern s32 battle_actor_pending_bit31_done(BattleActorArrivalDeparturePhasesObject *object);
extern void battle_state_free_rotation_track(BattleActorArrivalDeparturePhasesObject *object);
extern s16 battle_match_dispatch_list_nodes(BattleActorArrivalDeparturePhasesObject *object, s32 first, s32 second, void *model, void *arg4);
extern s16 battle_actor_find_record_with_callback(BattleActorArrivalDeparturePhasesInner *inner, s16 first, s16 second, s8 third);
extern s8 battle_name_classify_six_pairs(char *value);
extern void battle_record_apply_entry_30007(BattleActorArrivalDeparturePhasesObject *object, s32 mode, void *value);
extern void battle_slot_set_activity_mode_guarded(s32 index, s8 kind, s32 arg2, s32 arg3);
extern void battle_availability_bit_clear_if_inactive(s32 index);
extern void battle_character_record_history_value(BattleActorArrivalDeparturePhasesState *state);
extern s32 battle_status_window_test_mask(s16 index, u16 mask);
extern void battle_status_window_set_mask_gated(u8 index, s32 state);
extern s16 battle_slot_activity_mode(s16 index);
extern s32 battle_resources_ready(void);
extern s32 battle_actor_animation_in_six_groups(BattleActorArrivalDeparturePhasesObject *object);
extern void battle_character_draw_and_advance(BattleActorArrivalDeparturePhasesObject *object, s16 field, s32 arg2, s32 arg3, s16 value);

/* Clears every grid cell that still refers to this object. */
static inline void fn_80019F0C_clear_cells(s8 member)
{
    s16 i;
    s16 j;

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (battle_state.cells_14[i][j] == member) {
                battle_state.cells_14[i][j] = -1;
            }
        }
    }
}

void battle_actor_arrival_departure_phases(BattleActorArrivalDeparturePhasesObject *object)
{
    BattleActorArrivalDeparturePhasesInner *inner = object->inner_24;
    BattleActorArrivalDeparturePhasesState *state = object->inner_24->state_4C;
    void *model = object->inner_24->model_10->field_30;
    s16 output;
    s16 result;
    s16 found;

    battle_character_is_acting(state->field_00, object);
    switch (state->field_12) {
    case 0xB:
        if (battle_voice_is_ready(object) != 0) {
            state->field_12 = 1;
        }
        break;
    case 0:
        battle_slot_wait_bits |= 1 << state->field_00;
        if (battle_registry_resources_loaded() == 0) {
            break;
        }
        if (battle_match_list_predicate(model, 0xE, -1, 0x3B, 3, 2, state->field_298) != 0) {
            state->flags_F0 |= 0x20;
            if (battle_actor_request_voice_for_mode(object, 0xE, -1, 0xE, -1) != -1) {
                state->field_12 = 0xB;
            } else {
                state->field_12 = 1;
            }
            break;
        }
        state->field_12 = 1;
    case 1:
        state->flags_EC |= 0x100;
        state->flags_50 &= ~0xF0000000u;
        state->field_12 = 5;
    case 5:
        if (state->flags_EC & 2) {
            result = (s8)battle_actor_choose_record_for_motion(object, state->field_06, &output, state->field_08);
            if (result == 2) {
                battle_actor_start_motion(object, output);
                state->field_12 = 8;
            } else {
                battle_character_restart_looping_motion(object);
                state->field_12 = 2;
            }
        } else {
            result = (s8)battle_actor_choose_record_for_motion(object, 7, &output, -1);
            switch (result) {
            case 2:
                battle_actor_start_motion(object, output);
                state->field_12 = 9;
                break;
            case 1:
                battle_character_start_action_motion(object, 7, -1);
                state->field_E4 = state->field_E6;
            default:
                state->field_12 = 2;
                break;
            }
        }
        break;
    case 8:
        if (battle_actor_pending_bit31_done(object) != 0) {
            battle_character_restart_looping_motion(object);
            state->field_12 = 2;
        }
        break;
    case 9:
        if (battle_actor_pending_bit31_done(object) != 0) {
            battle_character_start_action_motion(object, 7, -1);
            state->field_E4 = state->field_E6;
            state->field_12 = 2;
        }
        break;
    case 2:
        battle_state_free_rotation_track(object);
        found = battle_match_dispatch_list_nodes(object, state->field_06, state->field_08, object->inner_24->model_10->field_30, state->field_298);
        result = battle_actor_find_record_with_callback(inner, 0xE, -1, 1);
        if (result < 0 && found == 0 && battle_name_classify_six_pairs(inner->model_10->field_0C) < 0 && found == 0) {
            battle_match_dispatch_list_nodes(object, state->field_06, state->field_08, battle_state.field_0C, battle_state.field_180);
        }
        battle_record_apply_entry_30007(object, 1, object->inner_24->model_10->field_30);
        if (battle_name_classify_six_pairs(inner->model_10->field_0C) < 0) {
            fn_80019F0C_clear_cells(state->field_00);
            battle_slot_set_activity_mode_guarded(state->field_00, 3, 0x1E, 1);
        }
        state->field_12 = 3;
        break;
    case 3:
        if (((state->field_70 != 0 && state->field_138 == 0) ||
             ((state->flags_EC & 0x20000000) && state->field_138 == 0)) &&
            !(state->flags_EC & 0x40000)) {
            state->field_12 = 4;
        }
        break;
    case 4:
        if (state->field_1DC != 0) {
            battle_availability_bit_clear_if_inactive(state->field_00);
            state->flags_F0 &= (u32)~1;
            battle_character_record_history_value(state);
        }
        state->field_134 = 1;
        if (battle_name_classify_six_pairs(inner->model_10->field_0C) >= 0 && battle_debug_root == 0 &&
            battle_status_window_test_mask(state->field_00, 2) == 0) {
            battle_status_window_set_mask_gated(state->field_00, 2);
            battle_slot_wait_bits |= 1 << state->field_00;
        }
        state->field_12 = 7;
        break;
    case 7:
        if (battle_name_classify_six_pairs(inner->model_10->field_0C) < 0 && battle_debug_root == 0) {
            state->field_1F8 = 3;
            if (battle_actor_animation_in_six_groups(object) != 0) {
                state->field_12 = 0xC;
            } else {
                state->field_12 = 0xA;
                return;
            }
        } else if (battle_debug_root == 0) {
            if (battle_slot_activity_mode(state->field_00) != 3) {
                battle_availability_bit_clear_if_inactive(state->field_00);
            }
            state->flags_EC &= 0xFFFFDFFF;
        }
        break;
    case 0xA:
        if (state->field_1F8 == 0) {
            if (battle_resources_ready() != 0) {
                state->flags_EC |= 0x400000u;
            }
        } else {
            state->field_1F8--;
        }
        return;
    case 0xC:
        if (state->field_1F8 == 0) {
            if (battle_resources_ready() != 0) {
                state->flags_EC |= 0x400000u;
                if (battle_actor_animation_in_six_groups(object) != 0) {
                    state->flags_50 |= 0x80000u;
                }
            }
        } else {
            state->field_1F8--;
        }
        break;
    }
    if (state->field_138 != 0) {
        state->field_138--;
    }
    battle_character_draw_and_advance(object, state->field_E4, 0, 0, state->field_02);
}

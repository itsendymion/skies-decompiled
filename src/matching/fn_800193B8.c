typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleActorDeparturePhasesPath {
    char pad_00[0x0c];
    char pad_0c[0x24];
    void *list_30;
} BattleActorDeparturePhasesPath;

typedef struct BattleActorDeparturePhasesState {
    s8 id_00;
    char pad_01[1];
    s16 type_02;
    char pad_04[0x0e];
    s16 state_12;
    char pad_14[0xd0];
    s16 field_e4;
    char pad_e6[6];
    u32 flags_ec;
    u32 flags_f0;
    char pad_f4[0x40];
    s32 field_134;
    s16 field_138;
    char pad_13a[0xa2];
    void *field_1dc;
    char pad_1e0[0x18];
    s16 field_1f8;
    char pad_1fa[0x12];
    s16 value_20c;
    s16 value_20e;
    s16 value_210;
    s16 value_212;
    char pad_214[0x84];
    void *field_298;
} BattleActorDeparturePhasesState;

typedef struct BattleActorDeparturePhasesInner {
    char pad_00[0x10];
    BattleActorDeparturePhasesPath *path_10;
    char pad_14[0x38];
    BattleActorDeparturePhasesState *state_4c;
} BattleActorDeparturePhasesInner;

typedef struct BattleActorDeparturePhasesObject {
    char pad_00[0x24];
    BattleActorDeparturePhasesInner *inner_24;
} BattleActorDeparturePhasesObject;

typedef struct GridState { u8 header[0x14]; s8 cells[9][9]; } GridState;
extern GridState battle_state;
extern s16 battle_slot_wait_bits;
extern void *battle_debug_root;

extern int battle_name_classify_six_pairs(const char *path);
extern s8 battle_actor_request_voice_for_mode(BattleActorDeparturePhasesObject *, s16, s16, s16, s16);
extern int battle_voice_is_ready(BattleActorDeparturePhasesObject *);
extern int battle_object_slot_active(BattleActorDeparturePhasesObject *);
extern s16 battle_match_dispatch_list_nodes(void *, int, int, void *, void *);
extern void battle_status_window_show_or_hide_gated(u8 index, int state);
extern void battle_slot_set_activity_mode_guarded(int, s8, int, int);
extern s16 battle_resources_pending_total(int);
extern void battle_character_record_history_value(BattleActorDeparturePhasesState *);
extern void battle_status_window_dispatch_gated(u8, s16);
extern int battle_character_restart_looping_motion(BattleActorDeparturePhasesObject *);
extern void battle_character_draw_and_advance(BattleActorDeparturePhasesObject *, s16, int, void *, s16);

static inline void fn_800193B8_clear_cells(s8 member)
{
    s16 i;
    s16 j;

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (battle_state.cells[i][j] == member) {
                battle_state.cells[i][j] = -1;
            }
        }
    }
}

void battle_actor_departure_phases(BattleActorDeparturePhasesObject *object) {
    BattleActorDeparturePhasesInner *inner = object->inner_24;
    BattleActorDeparturePhasesState *state = inner->state_4c;
    void *route_list = inner->path_10->list_30;
    void *list;

    switch (state->state_12) {
    case 0:
        if ((s8)battle_name_classify_six_pairs((const char *)inner->path_10 + 0x0c) >= 0) {
            *(u32 *)((u8 *)&battle_state + 0x6c) |= 0x400;
        }
        if ((s8)battle_actor_request_voice_for_mode(object, state->value_20c, state->value_20e,
                            state->value_210, state->value_212) != -1) {
            state->state_12 = 1;
        } else {
            state->state_12 = 2;
        }
        break;
    case 1:
        if ((s8)battle_voice_is_ready(object) == 0) {
            break;
        }
        state->state_12 = 2;
        /* fall through */
    case 2:
        state->state_12 = 3;
        break;
    case 3:
        if ((state->flags_f0 & 0x02000000) == 0) {
            if (battle_object_slot_active(object) != 0) {
                state->state_12 = 4;
            } else {
                battle_character_restart_looping_motion(object);
                state->field_1f8 = 0x3c;
                state->state_12 = 0x0c;
            }
            if ((s8)battle_name_classify_six_pairs((const char *)inner->path_10 + 0x0c) >= 0) {
                battle_match_dispatch_list_nodes(object, 20, -1, route_list, state->field_298);
            }
        }
        break;
    case 4: {
        battle_slot_wait_bits |= 1 << state->id_00;
        state->flags_ec |= 0x100;
        battle_character_restart_looping_motion(object);
        if ((s8)battle_name_classify_six_pairs((const char *)inner->path_10 + 0x0c) < 0) {
            list = *(void **)((u8 *)&battle_state + 0x180);
            battle_match_dispatch_list_nodes(object, 20, -1, *(void **)((u8 *)&battle_state + 0x0c), list);
            battle_status_window_show_or_hide_gated(state->id_00, 1);
            battle_slot_set_activity_mode_guarded(state->id_00, 3, 30, 1);
        }
        fn_800193B8_clear_cells(state->id_00);
        state->state_12 = 5;
        break;
    }
    case 5:
        if ((state->flags_ec & 0x00040000) == 0 && battle_resources_pending_total(1) == 0) {
            state->state_12 = 6;
        }
        break;
    case 6:
        battle_status_window_show_or_hide_gated(state->id_00, 0);
        if (state->field_1dc != 0) {
            battle_slot_wait_bits &= ~(1 << state->id_00);
            battle_character_record_history_value(state);
        }
        state->field_134 = 1;
        state->state_12 = 9;
        break;
    case 9:
        if ((s8)battle_name_classify_six_pairs((const char *)inner->path_10 + 0x0c) < 0 &&
            battle_debug_root == 0) {
            state->state_12 = 0x0b;
            state->field_1f8 = 3;
        } else {
            state->state_12 = 0x0c;
        }
        break;
    case 11:
        if (state->field_1f8 == 0) {
            state->flags_ec |= 0x00400000U;
        } else {
            state->field_1f8--;
        }
        return;
    case 12:
        if (state->field_1f8 == 30) {
            battle_status_window_dispatch_gated(state->id_00, 0);
        }
        if (state->field_1f8 == 0) {
            state->field_134 = 1;
            battle_character_record_history_value(state);
            if ((s8)battle_name_classify_six_pairs((const char *)inner->path_10 + 0x0c) >= 0) {
                *(u32 *)((u8 *)&battle_state + 0x6c) &= 0xfffffbff;
            }
        } else {
            state->field_1f8--;
        }
        break;
    }

    if (state->field_138 != 0) {
        state->field_138--;
    }
    battle_character_draw_and_advance(object, state->field_e4, 0, 0, state->type_02);
}

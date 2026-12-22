typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct ShipRouteAdvanceProgressEntry {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0C;
    s32 field_10;
    s32 field_14;
    void *field_18;
} ShipRouteAdvanceProgressEntry;

typedef struct ShipRouteAdvanceProgressState {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0C;
    u8 pad_10[0x0C];
    s32 field_1C;
    ShipRouteAdvanceProgressEntry entries[2];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    u32 field_68;
} ShipRouteAdvanceProgressState;

typedef struct ShipRouteAdvanceProgressRoot {
    u8 pad_00[0x10];
    void *data_10;
} ShipRouteAdvanceProgressRoot;

extern float ship_battle_clock;
extern s32 ship_round_start_clock;
extern s16 *ship_camera_step_codes;
extern s32 ship_view_side;
extern ShipRouteAdvanceProgressRoot *route_owners[2];
extern void ship_record_mark_pending(void *object);
extern void ship_record_release_on_mode_change(void *object);
extern void ship_camera_arm_follow_up_shot(ShipRouteAdvanceProgressState *state, s32 index, s32 first,
                        s32 second);
extern void ship_model_loader_release_path_twin(void);

s32 ship_route_advance_progress(ShipRouteAdvanceProgressState *state)
{
    s32 result = 0;
    s32 next;
    void *object;
    void *entry;
    s32 first;
    s32 second;

    state->field_04 = state->field_0C;
    state->field_0C = ship_camera_step_codes[((s32)ship_battle_clock - ship_round_start_clock) * 3];
    next = state->field_0C;

    if (next != state->field_04 && (next == 10 || next == 20)) {
        ship_record_release_on_mode_change(route_owners[0]->data_10);
        ship_record_release_on_mode_change(route_owners[1]->data_10);
        ship_model_loader_release_path_twin();
        state->field_64 = 0;
        state->field_68 = 0;
        state->field_08 = 0;
    }

    if (next == 0) {
        state->field_1C = ship_view_side;
    }
    if (next == 11) {
        state->field_1C = ship_view_side ^ 1;
    }

    if (state->field_68 != 0) {
        if (state->field_58 != 0) {
            state->field_58--;
            if (state->field_58 == 0) {
                state->field_64 = state->field_60;
                state->field_5C = 19;
            }
        }
        if (state->field_5C != 0) {
            state->field_5C--;
            if (state->field_5C == 0) {
                state->field_64 = 0;
                state->field_68 = 0;
            }
        }
    }

    if (state->field_64 != 0) {
        next = state->field_64;
        state->field_08 = next;
    } else if (state->field_08 != 0) {
        if (state->field_04 == state->field_0C) {
            next = state->field_08;
        } else {
            state->field_08 = 0;
        }
    }

    if (state->field_00 != next) {
        object = 0;
        entry = 0;
        if (next == 2) {
            object = state->entries[state->field_1C].field_18;
        }
        if (next == 12) {
            object = state->entries[state->field_1C].field_18;
        }
        if (next == 4) {
            first = 21;
            second = 22;
            entry = state->entries[state->field_1C].field_18;
        }
        if (next == 14) {
            first = 23;
            second = 24;
            entry = state->entries[state->field_1C].field_18;
        }

        if (entry != 0) {
            ship_camera_arm_follow_up_shot(state, state->field_1C, first, second);
        }

        if (object != 0) {
            if (*(s8 *)((u8 *)object + 0x28) == 0) {
                ship_record_mark_pending(object);
                next = state->field_00;
            } else {
                state->entries[state->field_1C].field_04 =
                    *(s32 *)((u8 *)object + 0x2C);
            }
        }

        if (next == 0) {
            state->entries[0].field_04 = 6;
            state->entries[1].field_04 = 6;
        }

        if (next != state->field_00) {
            state->field_00 = next;
            result = 1;
        }
    }

    return result;
}

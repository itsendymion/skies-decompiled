typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdMoveTowardAnimatingVector {
    f32 x;
    f32 y;
    f32 z;
} ScriptCmdMoveTowardAnimatingVector;

typedef struct ScriptCmdMoveTowardAnimatingState {
    u8 pad_000[0x38];
    ScriptCmdMoveTowardAnimatingVector position_038;
    u32 value_044;
    u32 value_048;
    u32 value_04C;
    u8 pad_050[0x98];
    void *current_E8;
    void *resource_EC;
    void *previous_F0;
    void *previous_resource_F4;
    u8 pad_0F8[0x0C];
    ScriptCmdMoveTowardAnimatingVector output_104;
    u32 output_110[3];
    u8 pad_11C[0x4C];
    s16 phase_168;
    u8 pad_16A[0x22];
    f32 value_18C;
    f32 value_190;
    u8 pad_194[4];
    u32 changed_198;
    u32 flag_19C;
    f32 value_1A0;
    u8 pad_1A4[0x68];
    u32 saved_20C;
    u32 saved_210;
    u32 saved_214;
} ScriptCmdMoveTowardAnimatingState;

typedef struct ScriptCmdMoveTowardAnimatingContext {
    u8 pad_000[8];
    ScriptCmdMoveTowardAnimatingState *state_008;
    u8 pad_00C[0x14];
    f32 value_020;
    u8 pad_024[0x154];
    s32 status_178;
} ScriptCmdMoveTowardAnimatingContext;

typedef struct ScriptCmdMoveTowardAnimatingObject {
    u8 pad_000[0x1D8];
    ScriptCmdMoveTowardAnimatingContext *context_1D8;
} ScriptCmdMoveTowardAnimatingObject;

typedef struct ScriptCmdMoveTowardAnimatingEvent {
    u8 pad_000[0x1C];
    ScriptCmdMoveTowardAnimatingVector position_01C;
    s32 mode_028;
    u32 selector_02C;
    s32 resource_030;
    f32 divisor_034;
} ScriptCmdMoveTowardAnimatingEvent;

__declspec(section ".sdata2") extern const f32 lbl_8034AA80;
__declspec(section ".sdata2") extern const f32 lbl_8034AA88;
__declspec(section ".sdata2") extern const f32 lbl_8034AA98;
__declspec(section ".sdata2") extern const f32 lbl_8034AA9C;

extern void points_to_rotation_checked(ScriptCmdMoveTowardAnimatingVector *first,
                        ScriptCmdMoveTowardAnimatingVector *second,
                        ScriptCmdMoveTowardAnimatingVector *output);
extern void angle_step_minimum(ScriptCmdMoveTowardAnimatingState *state,
                        void *value,
                        s32 mode,
                        void *target);
extern s32 actor_route_animation_if_new(s32 selector, ScriptCmdMoveTowardAnimatingState *state, f32 value);
extern void *route_chain_list_word(ScriptCmdMoveTowardAnimatingState *state, s32 selector);
extern s32 actor_step_angles_publish(ScriptCmdMoveTowardAnimatingState *state, f32 value);
extern void actor_copy_motion_state(ScriptCmdMoveTowardAnimatingObject *destination,
                        ScriptCmdMoveTowardAnimatingState *source);

s32 script_cmd_move_toward_animating(ScriptCmdMoveTowardAnimatingObject *object_arg,
                ScriptCmdMoveTowardAnimatingEvent *event_arg) {
    ScriptCmdMoveTowardAnimatingObject *object = object_arg;
    ScriptCmdMoveTowardAnimatingEvent *event = event_arg;
    ScriptCmdMoveTowardAnimatingContext *context = object->context_1D8;
    ScriptCmdMoveTowardAnimatingState *state = context->state_008;
    s16 phase;
    s32 status;
    s32 active;
    u32 saved_x;
    u32 saved_y;
    u32 saved_z;
    s32 accepted;

    if (context == 0) {
        active = 0;
    } else {
        status = context->status_178;
        active = status == 1 || status == 3;
        active = ((u32)-active | (u32)active) >> 31;
    }
    if (active != 0) {
        return 0;
    }

    phase = state->phase_168;
    switch (phase) {
    case 0: {
        ScriptCmdMoveTowardAnimatingVector position;
        f32 divisor;
        u32 selector;

        position.x = event->position_01C.x;
        position.y = event->position_01C.y;
        position.z = event->position_01C.z;
        if (lbl_8034AA9C == position.y) {
            position.y = state->position_038.y;
        }
        points_to_rotation_checked(&state->position_038,
                    &position,
                    (ScriptCmdMoveTowardAnimatingVector *)state->output_110);
        angle_step_minimum(state,
                    state->output_110,
                    event->mode_028,
                    (void *)&context->value_020);

        {
            s32 special_divisor;

            state->saved_20C = state->output_110[0];
            state->saved_210 = state->output_110[1];
            state->saved_214 = state->output_110[2];
            divisor = event->divisor_034;
            special_divisor = lbl_8034AA98 == divisor ||
                              lbl_8034AA80 == divisor;
            if (special_divisor != 0) {
                divisor = lbl_8034AA88;
            }
        }
        if (lbl_8034AA80 != divisor) {
            divisor = lbl_8034AA88 / divisor;
        }

        selector = event->selector_02C;
        if (selector == 0xFFFFFFFF) {
            state->previous_F0 = state->current_E8;
            state->value_1A0 = state->value_18C;
            state->current_E8 = 0;
            state->value_18C = lbl_8034AA80;
            state->value_190 = lbl_8034AA80;
            state->flag_19C = 1;
            state->changed_198 = 1;
        } else if (selector == 0x7FFFFFFF) {
            actor_route_animation_if_new(0xFF, state, divisor);
        } else {
            actor_route_animation_if_new(selector, state, divisor);
        }

        if (event->resource_030 == 0x7FFFFFFF) {
            state->previous_resource_F4 = state->resource_EC;
            state->resource_EC = 0;
        } else {
            void *resource = route_chain_list_word(state, event->resource_030);
            if (resource != state->resource_EC) {
                state->previous_resource_F4 = state->resource_EC;
                state->resource_EC = resource;
            }
        }
        state->phase_168 = 2;
        /* fall through */
    }
    case 1:
    case 2:
    state->output_104.x = state->position_038.x;
    state->output_104.y = state->position_038.y;
    state->output_104.z = state->position_038.z;

    {
        saved_x = state->value_044;
        saved_y = state->value_048;
        saved_z = state->value_04C;
        state->output_110[0] = state->saved_20C;
        state->output_110[1] = state->saved_210;
        state->output_110[2] = state->saved_214;
        accepted = actor_step_angles_publish(state, context->value_020);
        if (accepted != 0) {
            state->output_110[0] = saved_x;
            state->output_110[1] = saved_y;
            state->output_110[2] = saved_z;
            actor_copy_motion_state(object, state);
            return 0;
        }
        break;
    }
    default:
        break;
    }

    state->output_110[0] = saved_x;
    state->output_110[1] = saved_y;
    state->output_110[2] = saved_z;
    actor_copy_motion_state(object, state);
    return 1;
}

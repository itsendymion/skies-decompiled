typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

typedef struct ScriptCmdAnimateResource {
    u32 unknown_00;
    u32 value_04;
} ScriptCmdAnimateResource;

typedef struct ScriptCmdAnimateState {
    u8 pad_000[0xE8];
    ScriptCmdAnimateResource *current_E8;
    ScriptCmdAnimateResource *current_EC;
    ScriptCmdAnimateResource *previous_F0;
    ScriptCmdAnimateResource *previous_F4;
    u8 pad_0F8[0x168 - 0x0F8];
    s16 state_168;
    u8 pad_16A[6];
    u16 index_170;
    u16 previous_index_172;
    u8 pad_174[0x18C - 0x174];
    f32 phase_18C;
    f32 speed_190;
    u8 pad_194[4];
    u32 changed_198;
    s32 active_19C;
    f32 previous_phase_1A0;
    u8 pad_1A4[4];
    f32 limit_1A8;
} ScriptCmdAnimateState;

typedef struct ScriptCmdAnimateContainer {
    u8 pad_00[8];
    ScriptCmdAnimateState *state_08;
    u8 pad_0C[0x84];
    ScriptCmdAnimateResource *resource_90;
} ScriptCmdAnimateContainer;

typedef struct ScriptCmdAnimateRoot {
    u8 pad_000[0x1D8];
    ScriptCmdAnimateContainer *container_1D8;
} ScriptCmdAnimateRoot;

typedef struct ScriptCmdAnimateEvent {
    u8 pad_00[0x1C];
    u32 index_1C;
    u32 resource_20;
    f32 duration_24;
    f32 value_28;
    u32 mode_2C;
} ScriptCmdAnimateEvent;

__declspec(section ".sdata2") extern const f32 lbl_8034AA80;
__declspec(section ".sdata2") extern const f32 lbl_8034AA88;
__declspec(section ".sdata2") extern const f32 lbl_8034AA98;
__declspec(section ".sdata2") extern const f32 lbl_8034AAAC;

extern ScriptCmdAnimateResource *route_chain_list_word(ScriptCmdAnimateState *state, s32 index);
extern s32 actor_route_animation_rate(s32 index, ScriptCmdAnimateState *state, f32 value, f32 divisor);
extern f64 __fabs(f64 value);

s32 script_cmd_animate(ScriptCmdAnimateRoot *root, ScriptCmdAnimateEvent *event) {
    ScriptCmdAnimateContainer *container = root->container_1D8;
    ScriptCmdAnimateState *state = container->state_08;

    switch (state->state_168) {
    case 0: {
        u32 index;
        f32 duration;
        index = event->index_1C;
        state->index_170 = index;
        duration = event->duration_24;
        if (lbl_8034AA98 == duration) {
            duration = lbl_8034AA88;
        }
        if (lbl_8034AA80 == duration) {
            return 0;
        }
        duration = lbl_8034AA88 / duration;
        if (index == 0xFFFFFFFF) {
            state->previous_F0 = state->current_E8;
            state->previous_phase_1A0 = state->phase_18C;
            state->current_E8 = 0;
            state->phase_18C = lbl_8034AA80;
            state->speed_190 = lbl_8034AA80;
            state->active_19C = 1;
            state->changed_198 = 1;
            return 0;
        }
        if (actor_route_animation_rate(state->index_170, state, duration, event->value_28) == 0) {
            return 0;
        }
        if (event->resource_20 == 0x7FFFFFFF) {
            state->previous_F4 = state->current_EC;
            state->current_EC = 0;
        } else {
            ScriptCmdAnimateResource *resource = route_chain_list_word(state, event->resource_20);
            if (resource != state->current_EC) {
                state->previous_F4 = state->current_EC;
                state->current_EC = resource;
            }
        }
        if (event->mode_2C == 1) {
            container->resource_90 = state->current_E8;
            state->previous_index_172 = state->index_170;
            return 0;
        }
        state->state_168 = 1;
        /* fall through */
    }
    case 1:
        if (state->active_19C != 1 && lbl_8034AA80 != state->limit_1A8) {
            break;
        }
        state->state_168 = 2;
        /* fall through */
    case 2: {
        s32 index = event->index_1C;
        if (index == 0x7FFFFFFF) {
            state->phase_18C = lbl_8034AA80;
        } else if (index == 0x7FFFFFFE) {
            state->phase_18C = (f32)state->current_E8->value_04 - lbl_8034AA88;
        }

        if (lbl_8034AA80 < state->speed_190) {
            if (state->phase_18C >=
                (f32)state->current_E8->value_04 - lbl_8034AAAC) {
                state->speed_190 = lbl_8034AA80;
                state->phase_18C = (f32)state->current_E8->value_04 - lbl_8034AA88;
                return 0;
            }
            if (state->phase_18C + state->speed_190 >
                (f32)state->current_E8->value_04 - lbl_8034AA88) {
                event->index_1C = 0x7FFFFFFE;
            }
        } else {
            if (state->phase_18C < (f32)__fabs((f64)state->speed_190)) {
                if (lbl_8034AA80 != state->phase_18C) {
                    event->index_1C = 0x7FFFFFFF;
                } else {
                    state->speed_190 = lbl_8034AA80;
                    state->phase_18C = lbl_8034AA80;
                    return 0;
                }
            } else if (state->phase_18C + state->speed_190 < lbl_8034AA80) {
                event->index_1C = 0x7FFFFFFF;
            }
        }
        break;
    }
    default:
        break;
    }

    return 1;
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn80122508Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn80122508Vector;

typedef struct Fn80122508Transform {
    u8 pad_00[0x38];
    Fn80122508Vector position_38;
    s32 rotation_44[3];
} Fn80122508Transform;

typedef struct Fn80122508CounterState {
    u8 pad_00[0x14];
    s32 count_14;
    s32 count_18;
} Fn80122508CounterState;

typedef struct Fn80122508Owner Fn80122508Owner;

typedef struct Fn80122508State {
    u32 flags_00;
    s32 counter_04;
    s32 duration_08;
    u8 pad_0C[8];
    Fn80122508Vector start_14;
    Fn80122508Vector current_20;
    u8 pad_2C[0x0C];
    Fn80122508Vector end_38;
    s32 rotation_44[3];
    u8 pad_50[0x14];
    u16 identifier_64;
    u16 identifier_66;
    Fn80122508Transform *transform_68;
    Fn80122508Transform *output_6C;
    Fn80122508Transform *target_70;
    Fn80122508CounterState *counter_74;
    u8 pad_78[4];
    Fn80122508Owner *owner_7C;
} Fn80122508State;

struct Fn80122508Owner {
    u8 pad_000[0x1EF];
    u8 active_1EF;
    u8 pad_1F0[0x6C];
    Fn80122508State *state_25C;
};

typedef struct Fn80122508ReadyState {
    u8 pad_00[0x19];
    u8 state_19;
} Fn80122508ReadyState;

typedef struct Fn80122508ReadyChild {
    u8 pad_00[4];
    Fn80122508ReadyState *state;
} Fn80122508ReadyChild;

typedef struct Fn80122508Context {
    u8 pad_000[0x1D8];
    Fn80122508ReadyChild *child_1D8;
} Fn80122508Context;

typedef struct Fn80122508Matrix {
    f32 values[4][4];
} Fn80122508Matrix;

extern Fn80122508Context *actor_script_target(Fn80122508Owner *owner);
extern void ship_cannon_effect_anchor_setup(Fn80122508State *state, void *context);
extern void vec3_lerp_points(Fn80122508Vector *out, f32 t,
                        Fn80122508Vector *start, Fn80122508Vector *end);
extern void render_matrix_set_identity(Fn80122508Matrix *matrix);
extern void render_matrix_translate(Fn80122508Matrix *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(Fn80122508Matrix *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_get_translation(Fn80122508Matrix *matrix, f32 *output);
extern void script_request_queue(u16 identifier);
extern void script_request_queue_tag1(u16 identifier);

s32 ship_shot_tama01_step(Fn80122508Owner *owner) {
    Fn80122508Context *context;
    Fn80122508State *state;

    context = actor_script_target(owner);
    if (context->child_1D8->state->state_19 != 2) {
        return 0;
    }

    state = owner->state_25C;
    if (state == 0) {
        return 0;
    }

    if ((state->flags_00 & 0x40000000) == 0) {
        ship_cannon_effect_anchor_setup(state, context);
        return 0;
    }

    state->counter_04++;
    if ((state->flags_00 & 0x100) != 0) {
        if (state->counter_04 >= 0x14) {
            script_request_queue(state->identifier_64);
            state->flags_00 |= 0x80000000;
        }

        {
            Fn80122508Matrix matrix;
            Fn80122508Transform *transform = state->transform_68;
            Fn80122508Transform *target = state->target_70;

            render_matrix_set_identity(&matrix);
            render_matrix_translate(&matrix, transform->position_38.x,
                        transform->position_38.y, transform->position_38.z);
            render_matrix_rotate_yxz(&matrix, transform->rotation_44[0],
                        transform->rotation_44[1], transform->rotation_44[2]);
            render_matrix_translate(&matrix, state->current_20.x,
                        state->current_20.y, state->current_20.z);
            render_matrix_get_translation(&matrix, &target->position_38.x);
        }
    } else {
        f32 t;
        Fn80122508CounterState *counter = state->counter_74;

        t = (f32)state->counter_04 / (f32)state->duration_08;
        vec3_lerp_points(&state->output_6C->position_38, t,
                    &state->start_14, &state->end_38);

        if ((state->flags_00 & 1) != 0) {
            if (state->counter_04 >= state->duration_08) {
                state->counter_04 = 0;
                counter->count_14++;
                counter->count_18--;
                state->owner_7C->active_1EF = 1;
                state->flags_00 |= 0x100;
                script_request_queue_tag1(state->identifier_66);

                {
                    Fn80122508Matrix matrix;
                    Fn80122508Transform *transform = state->transform_68;
                    Fn80122508Transform *target = state->target_70;

                    render_matrix_set_identity(&matrix);
                    render_matrix_translate(&matrix, transform->position_38.x,
                                transform->position_38.y, transform->position_38.z);
                    render_matrix_rotate_yxz(&matrix, transform->rotation_44[0],
                                transform->rotation_44[1], transform->rotation_44[2]);
                    render_matrix_translate(&matrix, state->current_20.x,
                                state->current_20.y, state->current_20.z);
                    render_matrix_get_translation(&matrix, &target->position_38.x);
                }
            }
        } else if (state->counter_04 >= state->duration_08 + 0x96) {
            state->flags_00 |= 0x80000000;
            script_request_queue(state->identifier_64);
            state->owner_7C->active_1EF = 1;
        }
    }

    return 1;
}

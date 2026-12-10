typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn80121680Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn80121680Vector;

typedef struct Fn80121680Transform {
    u8 pad_00[0x38];
    Fn80121680Vector position_38;
    s32 rotation_44[3];
} Fn80121680Transform;

typedef struct Fn80121680Counter {
    u8 pad_00[0x14];
    s32 count_14;
    s32 count_18;
} Fn80121680Counter;

typedef struct Fn80121680Actor {
    u8 pad_00[0x1EF];
    u8 active_1EF;
} Fn80121680Actor;

typedef struct Fn80121680State {
    u32 flags_00;
    s32 counter_04;
    s32 duration_08;
    u8 pad_0C[8];
    u16 identifier_14;
    u16 identifier_16;
    Fn80121680Vector start_18;
    Fn80121680Vector end_24;
    u8 pad_30[0x18];
    Fn80121680Vector current_48;
    u8 pad_54[8];
    Fn80121680Transform *source_5C;
    Fn80121680Counter *counter_60;
    u8 pad_64[4];
    Fn80121680Transform *output_68;
    Fn80121680Transform *target_6C;
    Fn80121680Actor *actor_70;
} Fn80121680State;

typedef struct Fn80121680Owner {
    u8 pad_00[0x25C];
    Fn80121680State *state_25C;
} Fn80121680Owner;

typedef struct Fn80121680ReadyState {
    u8 pad_00[0x19];
    u8 state_19;
} Fn80121680ReadyState;

typedef struct Fn80121680ReadyChild {
    u8 pad_00[4];
    Fn80121680ReadyState *state;
} Fn80121680ReadyChild;

typedef struct Fn80121680Context {
    u8 pad_00[0x1D8];
    Fn80121680ReadyChild *child_1D8;
} Fn80121680Context;

typedef struct Fn80121680Matrix {
    f32 values[4][4];
} Fn80121680Matrix;

extern Fn80121680Context *actor_script_target(Fn80121680Owner *owner);
extern void ship_cannon_effect_route_setup(Fn80121680State *state, Fn80121680Context *context);
extern void vec3_lerp_points(Fn80121680Vector *out, f32 t,
                        Fn80121680Vector *start, Fn80121680Vector *end);
extern void render_matrix_set_identity(Fn80121680Matrix *matrix);
extern void render_matrix_translate(Fn80121680Matrix *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(Fn80121680Matrix *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_get_translation(Fn80121680Matrix *matrix, f32 *output);
extern void script_request_queue(u16 identifier);
extern void script_request_queue_tag1(u16 identifier);

s32 ship_shot_transition_task(Fn80121680Owner *owner) {
    Fn80121680Context *context;
    Fn80121680State *state;
    Fn80121680Transform *end;
    Fn80121680Counter *counter;

    context = actor_script_target(owner);
    if (context->child_1D8->state->state_19 != 2) {
        return 0;
    }

    state = owner->state_25C;
    if (state == 0) {
        return 0;
    }

    if ((state->flags_00 & 1) == 0) {
        ship_cannon_effect_route_setup(state, context);
        return 0;
    }

    end = (Fn80121680Transform *)&state->end_24;
    counter = state->counter_60;
    state->counter_04++;
    if ((state->flags_00 & 2) != 0) {
        if (state->counter_04 >= 0x3C) {
            state->flags_00 |= 0x80000000;
        }

        {
            Fn80121680Matrix matrix;
            end = state->source_5C;
            {
                Fn80121680Transform *target = state->target_6C;

                render_matrix_set_identity(&matrix);
                render_matrix_translate(&matrix, end->position_38.x,
                            end->position_38.y, end->position_38.z);
                render_matrix_rotate_yxz(&matrix, end->rotation_44[0],
                            end->rotation_44[1], end->rotation_44[2]);
                render_matrix_translate(&matrix, state->current_48.x,
                            state->current_48.y, state->current_48.z);
                render_matrix_get_translation(&matrix, &target->position_38.x);
            }
        }
    } else {
      if ((state->flags_00 & 0x100) != 0) {
        if (state->counter_04 >= state->duration_08) {
            state->counter_04 = 0;
            counter->count_14++;
            counter->count_18--;
            state->actor_70->active_1EF = 1;
            if ((state->flags_00 & 0x20000) == 0) {
                state->flags_00 |= 2;
                script_request_queue(state->identifier_14);
                script_request_queue_tag1(state->identifier_16);
                {
                    Fn80121680Matrix matrix;
                    Fn80121680Transform *source;
                    Fn80121680Transform *target;

                    source = state->source_5C;
                    target = state->target_6C;

                    render_matrix_set_identity(&matrix);
                    render_matrix_translate(&matrix, source->position_38.x,
                                source->position_38.y, source->position_38.z);
                    render_matrix_rotate_yxz(&matrix, source->rotation_44[0],
                                source->rotation_44[1], source->rotation_44[2]);
                    render_matrix_translate(&matrix, state->current_48.x,
                                state->current_48.y, state->current_48.z);
                    render_matrix_get_translation(&matrix, &target->position_38.x);
                }
            } else {
                state->flags_00 |= 0x80000000;
                script_request_queue(state->identifier_14);
            }
        }
    } else if (state->counter_04 >= state->duration_08 + 0x1E) {
        state->counter_04 = 0;
        state->flags_00 |= 0x80000000;
        script_request_queue(state->identifier_14);
        state->actor_70->active_1EF = 1;
    }

    if ((state->flags_00 & 0x10000) == 0) {
        f32 t;

        t = (f32)state->counter_04 / (f32)state->duration_08;
        vec3_lerp_points(&state->output_68->position_38, t,
                    &state->start_18, (Fn80121680Vector *)end);
    }
    }

    return 1;
}

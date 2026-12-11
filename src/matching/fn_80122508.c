typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ShipShotTama01StepVector {
    f32 x;
    f32 y;
    f32 z;
} ShipShotTama01StepVector;

typedef struct ShipShotTama01StepTransform {
    u8 pad_00[0x38];
    ShipShotTama01StepVector position_38;
    s32 rotation_44[3];
} ShipShotTama01StepTransform;

typedef struct ShipShotTama01StepCounterState {
    u8 pad_00[0x14];
    s32 count_14;
    s32 count_18;
} ShipShotTama01StepCounterState;

typedef struct ShipShotTama01StepOwner ShipShotTama01StepOwner;

typedef struct ShipShotTama01StepState {
    u32 flags_00;
    s32 counter_04;
    s32 duration_08;
    u8 pad_0C[8];
    ShipShotTama01StepVector start_14;
    ShipShotTama01StepVector current_20;
    u8 pad_2C[0x0C];
    ShipShotTama01StepVector end_38;
    s32 rotation_44[3];
    u8 pad_50[0x14];
    u16 identifier_64;
    u16 identifier_66;
    ShipShotTama01StepTransform *transform_68;
    ShipShotTama01StepTransform *output_6C;
    ShipShotTama01StepTransform *target_70;
    ShipShotTama01StepCounterState *counter_74;
    u8 pad_78[4];
    ShipShotTama01StepOwner *owner_7C;
} ShipShotTama01StepState;

struct ShipShotTama01StepOwner {
    u8 pad_000[0x1EF];
    u8 active_1EF;
    u8 pad_1F0[0x6C];
    ShipShotTama01StepState *state_25C;
};

typedef struct ShipShotTama01StepReadyState {
    u8 pad_00[0x19];
    u8 state_19;
} ShipShotTama01StepReadyState;

typedef struct ShipShotTama01StepReadyChild {
    u8 pad_00[4];
    ShipShotTama01StepReadyState *state;
} ShipShotTama01StepReadyChild;

typedef struct ShipShotTama01StepContext {
    u8 pad_000[0x1D8];
    ShipShotTama01StepReadyChild *child_1D8;
} ShipShotTama01StepContext;

typedef struct ShipShotTama01StepMatrix {
    f32 values[4][4];
} ShipShotTama01StepMatrix;

extern ShipShotTama01StepContext *actor_script_target(ShipShotTama01StepOwner *owner);
extern void ship_cannon_effect_anchor_setup(ShipShotTama01StepState *state, void *context);
extern void vec3_lerp_points(ShipShotTama01StepVector *out, f32 t,
                        ShipShotTama01StepVector *start, ShipShotTama01StepVector *end);
extern void render_matrix_set_identity(ShipShotTama01StepMatrix *matrix);
extern void render_matrix_translate(ShipShotTama01StepMatrix *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(ShipShotTama01StepMatrix *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_get_translation(ShipShotTama01StepMatrix *matrix, f32 *output);
extern void script_request_queue(u16 identifier);
extern void script_request_queue_tag1(u16 identifier);

s32 ship_shot_tama01_step(ShipShotTama01StepOwner *owner) {
    ShipShotTama01StepContext *context;
    ShipShotTama01StepState *state;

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
            ShipShotTama01StepMatrix matrix;
            ShipShotTama01StepTransform *transform = state->transform_68;
            ShipShotTama01StepTransform *target = state->target_70;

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
        ShipShotTama01StepCounterState *counter = state->counter_74;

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
                    ShipShotTama01StepMatrix matrix;
                    ShipShotTama01StepTransform *transform = state->transform_68;
                    ShipShotTama01StepTransform *target = state->target_70;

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

typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Transform {
    Vec3f position;
    s32 rotation[3];
} Transform;

typedef struct TransformSample {
    Vec3f position;
    s32 rotation[3];
    /* Matching-only: retail sample slots are 0x24 apart; callee writes 0x18. */
    char unused_layout_tail[0xC];
} TransformSample;

typedef struct Bounds {
    f32 value[21];
} Bounds;

typedef struct EffectState {
    u32 flags;
    char unknown_004[4];
    s32 sample_index;
    s32 side;
    s32 mode;
    char unknown_014[0xC];
    f32 current_x;
    f32 current_y;
    f32 current_z;
    char unknown_02C[0xC];
    Transform output;
    char unknown_050[0xC];
    f32 *range;
    Bounds *bounds;
    char unknown_064[0x14];
    s32 *identifier;
} EffectState;

typedef struct ReferenceState {
    char pad_000[0x48];
    s32 current;
} ReferenceState;

extern const f32 lbl_8034A0E8;
extern const f32 lbl_8034A0EC;
extern const f32 lbl_8034A0F0;
extern const f32 lbl_8034A0F4;
extern const f32 lbl_8034A0F8;
extern const f32 lbl_8034A0FC;

extern void ship_side_gather_bounds(s32 side, Bounds *bounds);
extern s32 ship_hit_cells_get_selector(s32 side);
extern s32 ship_effect_identifier_classify(s32 identifier);
extern u32 game_rand(void);
extern void render_matrix_set_identity(f32 matrix[12]);
extern void render_matrix_translate(f32 matrix[12], f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(f32 matrix[12], s32 x, s32 y, s32 z);
extern void ship_lane_table_sample(TransformSample *out, s32 index, f32 sample);
extern void ship_path_sample_forward(TransformSample *out, s32 index, f32 sample);
extern void scene_light_direction_angles(Vec3f *direction, s32 rotation[3]);
extern void render_matrix_get_translation(f32 matrix[12], Vec3f *output);

void ship_shot_tama01_place(EffectState *state, ReferenceState *reference)
{
    s32 rotation[3];
    Vec3f direction;
    f32 matrix[16];
    TransformSample reference_sample;
    TransformSample sample1;
    TransformSample sample0;
    Bounds bounds;
    Transform *output;
    Bounds *bounds_ptr;
    f32 *range;
    s32 identifier;
    s32 effect_class;
    s32 current;
    s32 reference_current;
    s32 delta;
    s8 selector;
    f32 target_x;
    f32 target_y;
    f32 x;
    f32 random_value;

    output = &state->output;
    reference_current = reference->current;
    current = output->rotation[1];
    delta = (s32)((u32)current - (u32)reference_current);
    bounds_ptr = &bounds;

    if (delta >= 0x8000) {
        do {
            delta = (s32)((u32)delta - 0x10000U);
        } while (delta >= 0x8000);
    } else if (delta < -0x8000) {
        do {
            delta = (s32)((u32)delta + 0x10000U);
        } while (delta < -0x8000);
    }

    identifier = *state->identifier;
    ship_side_gather_bounds(state->side, bounds_ptr);
    selector = ship_hit_cells_get_selector(state->side) & 3;
    effect_class = ship_effect_identifier_classify(identifier);
    if (effect_class != 0) {
        selector = 2;
    }
    state->bounds = bounds_ptr;

    if ((state->flags & 1) != 0) {
        render_matrix_set_identity(matrix);
        render_matrix_translate(matrix, output->position.x, output->position.y, output->position.z);
        render_matrix_rotate_yxz(matrix, output->rotation[0], output->rotation[1],
                     output->rotation[2]);

        if (selector == 0) {
            f32 extent0;
            f32 extent1;

            state->range = &bounds_ptr->value[13];
            range = state->range;
            state->current_x = state->bounds->value[2];

            extent0 = range[1];
            x = -extent0 + (extent0 + range[0]) * (lbl_8034A0E8 * (f32)(s32)game_rand());
            state->current_y = x;
            extent1 = range[3];
            x = -extent1 + (extent1 + range[2]) * (lbl_8034A0E8 * (f32)(s32)game_rand());
            state->current_z = x;
            state->mode = 1;
            if (state->current_y > lbl_8034A0EC) {
                game_rand();
            } else {
                game_rand();
            }
            if (state->current_z > lbl_8034A0EC) {
                game_rand();
            } else {
                game_rand();
            }
        }

        if (selector == 1) {
            f32 extent0;
            f32 extent1;

            state->range = &bounds_ptr->value[17];
            range = state->range;
            state->current_x = -state->bounds->value[3];

            extent0 = range[1];
            x = -extent0 + (extent0 + range[0]) * (lbl_8034A0E8 * (f32)(s32)game_rand());
            state->current_y = x;
            extent1 = range[2];
            x = -extent1 + (extent1 + range[3]) * (lbl_8034A0E8 * (f32)(s32)game_rand());
            state->current_z = x;
            state->mode = 2;
            if (state->current_y > lbl_8034A0EC) {
                game_rand();
            } else {
                game_rand();
            }
            if (state->current_z > lbl_8034A0EC) {
                game_rand();
            } else {
                game_rand();
            }
        }

        if (selector == 2) {
            f32 extent0;
            f32 extent1;

            state->range = &bounds_ptr->value[5];
            range = state->range;

            extent0 = range[2];
            x = -extent0 + (extent0 + range[3]) * (lbl_8034A0E8 * (f32)(s32)game_rand());
            state->current_x = x;
            extent1 = range[1];
            x = -extent1 + (extent1 + range[0]) * (lbl_8034A0E8 * (f32)(s32)game_rand());
            state->current_y = x;
            state->current_z = state->bounds->value[0];
            state->mode = 3;
            if (state->current_y > lbl_8034A0EC) {
                game_rand();
            } else {
                game_rand();
            }
            if (state->current_z > lbl_8034A0EC) {
                game_rand();
            } else {
                game_rand();
            }
        }

        if (selector == 3) {
            f32 extent0;
            f32 extent1;

            state->range = &bounds_ptr->value[9];
            range = state->range;

            extent0 = range[3];
            x = -extent0 + (extent0 + range[2]) * (lbl_8034A0E8 * (f32)(s32)game_rand());
            state->current_x = x;
            extent1 = range[1];
            x = -extent1 + (extent1 + range[0]) * (lbl_8034A0E8 * (f32)(s32)game_rand());
            state->current_y = x;
            state->current_z = -state->bounds->value[1];
            state->mode = 4;
            if (state->current_y > lbl_8034A0EC) {
                game_rand();
            } else {
                game_rand();
            }
            if (state->current_z > lbl_8034A0EC) {
                game_rand();
            } else {
                game_rand();
            }
        }

        if ((state->mode == 3) | (state->mode == 4)) {
            f32 adjustment = state->bounds->value[2] - state->bounds->value[3];
            state->current_x += adjustment * lbl_8034A0F0;
        }
        if ((state->mode == 1) | (state->mode == 2)) {
            f32 adjustment = state->bounds->value[0] - state->bounds->value[1];
            state->current_z += adjustment * lbl_8034A0F0;
        }
        state->current_y += state->bounds->value[4];

        if (effect_class == 1) {
            s32 sample_index = state->sample_index;
            ship_lane_table_sample(&reference_sample, 1, (f32)sample_index);
            ship_path_sample_forward(&sample0, 0, (f32)sample_index);
            ship_path_sample_forward(&sample1, 1, (f32)sample_index);

            direction.x = sample0.position.x - sample1.position.x;
            direction.y = sample0.position.y - sample1.position.y;
            direction.z = sample0.position.z - sample1.position.z;
            scene_light_direction_angles(&direction, rotation);

            render_matrix_translate(matrix, reference_sample.position.x,
                         reference_sample.position.y, reference_sample.position.z);
            render_matrix_rotate_yxz(matrix, rotation[0], rotation[1], rotation[2]);
            render_matrix_translate(matrix, state->current_x, state->current_y,
                         state->current_z);
        }

        if (effect_class == 2) {
            f32 z;

            target_x = state->current_x;
            target_y = state->current_y;
            if ((s8)ship_hit_cells_get_selector(state->side) == 3) {
                z = -state->bounds->value[1];
            } else {
                z = state->current_z;
            }
            render_matrix_translate(matrix, target_x, target_y, z);
        }

        if (effect_class == 0) {
            render_matrix_translate(matrix, state->current_x, state->current_y,
                         state->current_z);
        }

        render_matrix_get_translation(matrix, &output->position);
    } else {
        random_value = (f32)(s32)game_rand() * lbl_8034A0E8;
        random_value = lbl_8034A0F4 * random_value - lbl_8034A0F8;

        if (selector == 0) {
            state->range = &bounds_ptr->value[13];
            state->mode = 1;
        }
        if (selector == 1) {
            state->range = &bounds_ptr->value[17];
            state->mode = 2;
        }
        if (selector == 2) {
            state->range = &bounds_ptr->value[5];
            state->mode = 3;
        }
        if (selector == 3) {
            state->range = &bounds_ptr->value[9];
            state->mode = 4;
        }

        range = state->range;
        if (random_value >= lbl_8034A0EC) {
            random_value += lbl_8034A0FC * range[0];
        } else {
            random_value -= lbl_8034A0FC * range[1];
        }
        output->position.y += random_value;
    }
}

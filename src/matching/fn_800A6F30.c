typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef unsigned char u8;

#pragma fp_contract on

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec3s32 {
    s32 x;
    s32 y;
    s32 z;
} Vec3s32;

typedef struct Entry {
    u8 pad_00[0x48];
    u32 render_mode_48;
    u8 pad_4C[0x54 - 0x4C];
    u32 transform_mode_54;
    u8 pad_58[0x60 - 0x58];
    u32 fade_in_start_60;
    u32 fade_in_span_64;
    u32 fade_out_span_68;
    u32 fade_out_start_6C;
    u32 motion_start_70;
    u32 motion_end_74;
    u32 color_start_78;
    u32 color_span_7C;
    u32 color2_start_80;
    u32 color2_span_84;
    u32 rotation_start_88;
    u32 rotation_end_8C;
    f32 distance_90;
    Vec3 motion_step_94;
    Vec3s32 rotation_step_A0;
    Vec3 color_step_AC;
    Vec3 color2_step_B8;
    u32 mode_x_C4;
    u32 mode_y_C8;
} Entry;

typedef struct Context {
    u8 pad_00[0x10];
    Entry *entry_10;
} Context;

typedef struct Object Object;

typedef struct Task {
    u8 pad_00[0x24];
    Object *owner_24;
} Task;

typedef struct Work {
    Task *source_task_00;
    s32 loop_04;
    void *cached_08;
    s32 count_0C;
    void *table_10;
    u32 frame_14;
    s32 delay_18;
    s32 index_1C;
} Work;

struct Object {
    u8 pad_000[0x1C];
    f32 scale_01C;
    u8 pad_020[0x38 - 0x20];
    Vec3 position_038;
    Vec3s32 rotation_044;
    Vec3 color_050;
    Vec3 scale_05C;
    u8 pad_068[0xE4 - 0x68];
    void *handle_0E4;
    void *animation_0E8;
    u8 pad_0EC[0x100 - 0xEC];
    void *resource_100;
    u8 pad_104[0x18C - 0x104];
    f32 frame_18C;
    u8 pad_190[0x1C8 - 0x190];
    Context *context_1C8;
    u8 pad_1CC[0x20C - 0x1CC];
    Vec3s32 orientation_20C;
    u8 pad_218[0x24C - 0x218];
    Vec3 position_24C;
};

/*
 * Initial values for this function's local vectors. The compiler addresses
 * them from the unit's shared .rodata base (particle_vector_constants), so the images of
 * the unit's other functions precede them.
 */
typedef struct ModelEffectPlaceParticleConstants {
    u8 pad_000[0x9C];
    Vec3 motion_9C;
    Vec3 scale_A8;
    Vec3s32 rotation_B4;
    Vec3 anim_position_C0;
    Vec3s32 anim_rotation_CC;
    Vec3 anim_scale_D8;
    Vec3 forward_E4;
} ModelEffectPlaceParticleConstants;

extern ModelEffectPlaceParticleConstants particle_vector_constants;
extern f32 camera_view[3];

extern void point_push_from_origin(Vec3 *point, Vec3 *origin, f32 distance);
extern u32 pair_table_second_word(void *table, s32 index, s32 count);
extern void matrix_rotation_angles_yxz(void *matrix, Vec3s32 *rotation);
extern void motion_sample_first_node(void *animation, Vec3 *position, Vec3s32 *rotation, Vec3 *scale, f32 frame);
extern void texcoord_clear_tree_flags(void *handle);
extern void texcoord_translate_tree_forward(void *handle, s16 x, s16 y, s32 mode);
extern void render_matrix_set_identity(void *matrix);
extern void direction_to_rotation(Vec3 *vector, Vec3s32 *angles);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(void *matrix, Vec3 *input, Vec3 *output);

/* True unless the source effect is in handle mode 1 with a live handle. */
static inline s32 UsesDirectPath(Object *object, Work *work)
{
    return work->source_task_00->owner_24->context_1C8->entry_10->render_mode_48 == 0 ||
           (work->source_task_00->owner_24->context_1C8->entry_10->render_mode_48 == 1 &&
            object->handle_0E4 == 0);
}

void model_effect_place_particle(Object *object, Work *work)
{
    ModelEffectPlaceParticleConstants *constants = &particle_vector_constants;
    f32 matrix[0x10];
    Vec3 motion = constants->motion_9C;
    Vec3 origin;
    Vec3 delta;
    Vec3 scale = constants->scale_A8;
    Vec3s32 rotation = constants->rotation_B4;
    Vec3s32 angles;
    Vec3 anim_position;
    Vec3s32 anim_rotation;
    Vec3 anim_scale;
    Vec3 transformed;
    s32 orientation_x;
    s32 orientation_y;
    s32 orientation_z;
    Object *source;
    f32 distance;
    u32 start;
    u32 fade_start;
    u32 end;
    u32 count;
    s32 mode;
    u16 mode_x;
    u16 mode_y;

    source = work->source_task_00->owner_24;
    distance = source->context_1C8->entry_10->distance_90;
    if (distance < 0.0f) {
        distance *= -1.0f;
    }

    object->position_038.x = source->position_24C.x;
    object->position_038.y = source->position_24C.y;
    object->position_038.z = source->position_24C.z;
    orientation_x = source->orientation_20C.x;
    orientation_y = source->orientation_20C.y;
    orientation_z = source->orientation_20C.z;
    origin.x = camera_view[0];
    origin.y = camera_view[1];
    origin.z = camera_view[2];
    point_push_from_origin(&object->position_038, &origin, -distance);
    delta.x = origin.x - source->position_24C.x;
    delta.y = origin.y - source->position_24C.y;
    delta.z = origin.z - source->position_24C.z;

    if (UsesDirectPath(object, work) && object->animation_0E8 != 0) {
        anim_position = constants->anim_position_C0;
        anim_rotation = constants->anim_rotation_CC;
        anim_scale = constants->anim_scale_D8;
        motion_sample_first_node(object->animation_0E8, &anim_position, &anim_rotation, &anim_scale,
                    object->frame_18C);
        motion.x = anim_position.x;
        motion.y = anim_position.y;
        motion.z = anim_position.z;
        rotation.z = anim_rotation.z;
        scale.x = anim_scale.x;
        scale.y = anim_scale.y;
        scale.z = anim_scale.z;
    }

    start = source->context_1C8->entry_10->motion_start_70;
    end = source->context_1C8->entry_10->motion_end_74;
    if (work->frame_14 >= start && (work->frame_14 < end || end == 0)) {
        motion.x += source->context_1C8->entry_10->motion_step_94.x * (f32)(work->frame_14 - start + 1);
        motion.y += source->context_1C8->entry_10->motion_step_94.y * (f32)(work->frame_14 - start + 1);
        motion.z += source->context_1C8->entry_10->motion_step_94.z * (f32)(work->frame_14 - start + 1);
    } else if (work->frame_14 >= start && work->frame_14 >= end && end != 0) {
        motion.x += source->context_1C8->entry_10->motion_step_94.x * (f32)(end - start + 1);
        motion.y += source->context_1C8->entry_10->motion_step_94.y * (f32)(end - start + 1);
        motion.z += source->context_1C8->entry_10->motion_step_94.z * (f32)(end - start + 1);
    }

    start = source->context_1C8->entry_10->color_start_78;
    count = source->context_1C8->entry_10->color_span_7C + 1;
    if (work->frame_14 >= start && work->frame_14 < start + count) {
        object->color_050.x += source->context_1C8->entry_10->color_step_AC.x;
        object->color_050.y += source->context_1C8->entry_10->color_step_AC.y;
        object->color_050.z += source->context_1C8->entry_10->color_step_AC.z;
    }
    if (object->color_050.x < 0.0f) {
        object->color_050.x = 0.0f;
    }
    if (object->color_050.y < 0.0f) {
        object->color_050.y = 0.0f;
    }
    if (object->color_050.z < 0.0f) {
        object->color_050.z = 0.0f;
    }

    start = source->context_1C8->entry_10->color2_start_80;
    count = source->context_1C8->entry_10->color2_span_84 + 1;
    if (work->frame_14 >= start && work->frame_14 < start + count) {
        object->color_050.x += source->context_1C8->entry_10->color2_step_B8.x;
        object->color_050.y += source->context_1C8->entry_10->color2_step_B8.y;
        object->color_050.z += source->context_1C8->entry_10->color2_step_B8.z;
    }
    if (object->color_050.x < 0.0f) {
        object->color_050.x = 0.0f;
    }
    if (object->color_050.y < 0.0f) {
        object->color_050.y = 0.0f;
    }
    if (object->color_050.z < 0.0f) {
        object->color_050.z = 0.0f;
    }

    fade_start = source->context_1C8->entry_10->fade_in_start_60;
    count = source->context_1C8->entry_10->fade_in_span_64 + 1;
    if (work->frame_14 >= fade_start && work->frame_14 < fade_start + count) {
        object->scale_01C = -1.0f + 1.0f / (f32)count * (f32)(work->frame_14 - fade_start + 1);
    } else if (work->frame_14 < fade_start) {
        object->scale_01C = -1.0f;
    } else {
        object->scale_01C = 0.0f;
    }

    count = source->context_1C8->entry_10->fade_out_span_68 + 1;
    if (source->context_1C8->entry_10->fade_out_start_6C != 0 && work->frame_14 > source->context_1C8->entry_10->fade_out_start_6C) {
        object->scale_01C = -1.0f / (f32)count * (f32)(work->frame_14 - source->context_1C8->entry_10->fade_out_start_6C);
    }
    if (object->scale_01C < -1.0f) {
        object->scale_01C = -1.0f;
    }

    if (object->resource_100 != 0) {
        if (work->delay_18 == 0 && work->index_1C < work->count_0C) {
            work->index_1C++;
            if (work->index_1C == work->count_0C && work->loop_04 == 1) {
                work->index_1C = 0;
            }
            if (work->index_1C < work->count_0C) {
                work->delay_18 = pair_table_second_word(work->table_10, work->index_1C, work->count_0C) - 1;
            }
        } else if (work->index_1C != work->count_0C) {
            work->delay_18--;
        }
        if (work->index_1C == work->count_0C && work->index_1C > 0) {
            work->index_1C = work->count_0C - 1;
        }
    }

    if (UsesDirectPath(object, work) || work->source_task_00->owner_24->context_1C8->entry_10->transform_mode_54 == 1) {
        start = source->context_1C8->entry_10->rotation_start_88;
        end = source->context_1C8->entry_10->rotation_end_8C;
        if (work->frame_14 >= start && (work->frame_14 < end || end == 0)) {
            rotation.z += source->context_1C8->entry_10->rotation_step_A0.z * (work->frame_14 - start + 1);
        } else if (work->frame_14 >= start && work->frame_14 >= end && end != 0) {
            rotation.z += source->context_1C8->entry_10->rotation_step_A0.z * (end - start + 1);
        }
    } else if (work->source_task_00->owner_24->context_1C8->entry_10->transform_mode_54 == 0) {
        start = source->context_1C8->entry_10->rotation_start_88;
        end = source->context_1C8->entry_10->rotation_end_8C;
        if (work->frame_14 >= start && (work->frame_14 < end || end == 0)) {
            count = work->frame_14 - start + 1;
            rotation.x = source->context_1C8->entry_10->rotation_step_A0.x * count;
            rotation.y = source->context_1C8->entry_10->rotation_step_A0.y * count;
            rotation.z = source->context_1C8->entry_10->rotation_step_A0.z * count;
        } else if (work->frame_14 >= start && work->frame_14 >= end && end != 0) {
            count = end - start + 1;
            rotation.x = source->context_1C8->entry_10->rotation_step_A0.x * count;
            rotation.y = source->context_1C8->entry_10->rotation_step_A0.y * count;
            rotation.z = source->context_1C8->entry_10->rotation_step_A0.z * count;
        }
    }

    mode = -1;
    mode_x = source->context_1C8->entry_10->mode_x_C4;
    mode_y = source->context_1C8->entry_10->mode_y_C8;
    if (!UsesDirectPath(object, work)) {
        if (mode_x != 0 && mode_y != 0) {
            mode = 2;
        } else if (mode_x != 0) {
            mode = 0;
        } else if (mode_y != 0) {
            mode = 1;
        }
        if (mode != -1) {
            texcoord_clear_tree_flags(object->handle_0E4);
        }
        texcoord_translate_tree_forward(object->handle_0E4, mode_x, mode_y, mode);
    }

    transformed = constants->forward_E4;
    render_matrix_set_identity(matrix);
    direction_to_rotation(&delta, &angles);
    render_matrix_rotate_zyx(matrix, orientation_x, orientation_y, orientation_z);
    render_matrix_transform_point(matrix, &motion, &transformed);
    object->position_038.x += transformed.x;
    object->position_038.y += transformed.y;
    object->position_038.z += transformed.z;
    render_matrix_set_identity(matrix);
    render_matrix_rotate_zyx(matrix, rotation.x, rotation.y, rotation.z);
    matrix_rotation_angles_yxz(matrix, &object->rotation_044);
    object->scale_05C.x = scale.x;
    object->scale_05C.y = scale.y;
    object->scale_05C.z = scale.z;
}

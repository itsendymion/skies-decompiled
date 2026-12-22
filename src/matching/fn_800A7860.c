typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef struct Vec3 { f32 x,y,z; } Vec3;
typedef struct Angles { s32 x,y,z; } Angles;
typedef struct Record { s32 resource, duration; } Record;
typedef struct GeometryConfig {
    u8 pad_00[0x24];
    u32 render_mode;
    u8 pad_28[8];
    u32 transform_mode;
    u8 pad_34[8];
    u32 fade_start, fade_length, fade_out_length, fade_end;
    u32 move_start, move_end;
    u32 scale_start, scale_length, scale2_start, scale2_length;
    u32 rotate_start, rotate_end;
    f32 distance;
    Vec3 movement;
    Angles rotation;
    u8 pad_88[0xC];
    Vec3 scale_delta, scale2_delta;
    u32 first, second;
} GeometryConfig;
typedef struct Holder { u8 pad[0x10]; GeometryConfig *entry; } Holder;
typedef struct Object {
    u8 pad_00[0x1C];
    f32 opacity;
    u8 pad_20[0x18];
    Vec3 position;
    Angles angles;
    Vec3 scale;
    u8 pad_5C[0x88];
    void *handle;
    u8 pad_E8[0x18];
    void *resource;
    u8 pad_104[0xC4];
    Holder *holder;
    u8 pad_1CC[0x40];
    Angles orientation;
    u8 pad_218[0x34];
    Vec3 origin;
} Object;
typedef struct Task { u8 pad[0x24]; Object *owner; } Task;
typedef struct State {
    Task *task;
    s32 repeat;
    void *cached;
    s32 count;
    Record *records;
    u32 tick;
    s32 remaining, index;
} State;
extern Vec3 camera_view;
extern void point_push_from_origin(Vec3 *point, Vec3 *origin, f32 distance);
/*
 * Returns records[index].duration. The definition takes (records, index);
 * retail passes the record count as a third argument (it is already in r5
 * from the preceding index < count test), like the accepted siblings
 * model_effect_place_particle and particle_burst_child_task.
 */
extern s32 pair_table_second_word(Record *records, s32 index, s32 count);
extern void texcoord_translate_tree_forward(void *handle, s16 first, s16 second, s32 mode);
extern void render_matrix_set_identity(void *matrix);
extern void direction_to_rotation(Vec3 *vector, Angles *angles);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(void *matrix, Vec3 *input, Vec3 *output);

/*
 * Initial values for this function's local vectors. The compiler addresses
 * them from the unit's shared .rodata base (particle_vector_constants); the images of the
 * unit's later functions precede them, so pad_00 is a matching-only layout
 * declaration, as in the accepted twin model_effect_place_particle
 * (+0x9C) and putmodel_ex_step_pose. This unit does not own that data.
 */
typedef struct GeometryEffectPlaceParticleConstants {
    u8 pad_00[0x78];
    Vec3 movement_78;
    Angles rotation_84;
    Vec3 translated_90;
} GeometryEffectPlaceParticleConstants;
extern GeometryEffectPlaceParticleConstants particle_vector_constants;

/*
 * Per-frame update of a geometry effect object that follows its source task's
 * owner: places it at the owner's origin pushed back by the configured
 * distance, applies the movement, scale, fade and rotation schedules, steps the
 * frame animation and transforms the movement into world space.
 */
void geometry_effect_place_particle(Object *object, State *state) {
    GeometryEffectPlaceParticleConstants *constants = &particle_vector_constants;
    Vec3 movement = constants->movement_78;
    Vec3 origin;
    Vec3 difference;
    Angles rotation = constants->rotation_84;
    Angles direction;
    s32 x, y, z;
    Object *source;
    f32 distance;
    u8 matrix[0x40];
    source = state->task->owner;
    distance = source->holder->entry->distance;
    if (distance < 0.0f) distance *= -1.0f;
    object->position.x = source->origin.x;
    object->position.y = source->origin.y;
    object->position.z = source->origin.z;
    x = source->orientation.x;
    y = source->orientation.y;
    z = source->orientation.z;
    origin.x = camera_view.x;
    origin.y = camera_view.y;
    origin.z = camera_view.z;
    point_push_from_origin(&object->position, &origin, -distance);
    difference.x = origin.x - source->origin.x;
    difference.y = origin.y - source->origin.y;
    difference.z = origin.z - source->origin.z;
    {
        u32 tick = state->tick;
        u32 start = source->holder->entry->move_start;
        u32 end = source->holder->entry->move_end;
        if (tick >= start && (tick < end || end == 0)) {
            movement.x = source->holder->entry->movement.x * (f32)(state->tick - start + 1);
            movement.y = source->holder->entry->movement.y * (f32)(state->tick - start + 1);
            movement.z = source->holder->entry->movement.z * (f32)(state->tick - start + 1);
        } else if (tick >= start && tick >= end && end != 0) {
            movement.x = source->holder->entry->movement.x * (f32)(end - start + 1);
            movement.y = source->holder->entry->movement.y * (f32)(end - start + 1);
            movement.z = source->holder->entry->movement.z * (f32)(end - start + 1);
        }
    }
    {
    u32 start = source->holder->entry->scale_start;
    u32 duration = source->holder->entry->scale_length + 1;
    if (state->tick >= start && state->tick < start + duration) {
        object->scale.x += source->holder->entry->scale_delta.x;
        object->scale.y += source->holder->entry->scale_delta.y;
        object->scale.z += source->holder->entry->scale_delta.z;
    }
    }
    if (object->scale.x < 0.0f) object->scale.x = 0.0f;
    if (object->scale.y < 0.0f) object->scale.y = 0.0f;
    if (object->scale.z < 0.0f) object->scale.z = 0.0f;
    {
    u32 start = source->holder->entry->scale2_start;
    u32 duration = source->holder->entry->scale2_length + 1;
    if (state->tick >= start && state->tick < start + duration) {
        object->scale.x += source->holder->entry->scale2_delta.x;
        object->scale.y += source->holder->entry->scale2_delta.y;
        object->scale.z += source->holder->entry->scale2_delta.z;
    }
    }
    if (object->scale.x < 0.0f) object->scale.x = 0.0f;
    if (object->scale.y < 0.0f) object->scale.y = 0.0f;
    if (object->scale.z < 0.0f) object->scale.z = 0.0f;
    {
        u32 tick = state->tick;
        u32 duration = source->holder->entry->fade_length + 1;
        u32 start = source->holder->entry->fade_start;
        if (tick >= start && tick < start + duration) {
            object->opacity = (1.0f / (f32)duration) * (f32)(tick - start + 1) + -1.0f;
        } else if (tick < start) {
            object->opacity = -1.0f;
        } else {
            object->opacity = 0.0f;
        }
    }
    {
        u32 duration = source->holder->entry->fade_out_length + 1;
        u32 end = source->holder->entry->fade_end;
        if (state->tick > end) {
            object->opacity = (-1.0f / (f32)duration) * (f32)(state->tick - end);
        }
    }
    if (object->resource != 0) {
        if (state->remaining == 0 && state->index < state->count) {
            state->index++;
            if (state->index == state->count && state->repeat == 1) state->index = 0;
            if (state->index < state->count) {
                state->remaining = pair_table_second_word(state->records, state->index, state->count) - 1;
            }
        } else if (state->index != state->count) {
            state->remaining--;
        }
        if (state->index == state->count && state->index > 0) state->index = state->count - 1;
    }
    {
        u32 render_mode = state->task->owner->holder->entry->render_mode;
        s32 render_path = render_mode == 0 || (render_mode == 1 && object->handle == 0);
        if (render_path || state->task->owner->holder->entry->transform_mode == 1) {
            u32 tick = state->tick;
            u32 start = source->holder->entry->rotate_start;
            u32 end = source->holder->entry->rotate_end;
            if (tick >= start && (tick < end || end == 0)) {
                rotation.z = (s32)(182.04445f * (f32)source->holder->entry->rotation.z) * (tick - start + 1);
            } else if (tick >= start && tick >= end && end != 0) {
                rotation.z = (s32)(182.04445f * (f32)source->holder->entry->rotation.z) * (end - start + 1);
            }
        } else if (state->task->owner->holder->entry->transform_mode == 0) {
            u32 tick = state->tick;
            u32 start = source->holder->entry->rotate_start;
            u32 end = source->holder->entry->rotate_end;
            if (tick >= start && (tick < end || end == 0)) {
                rotation.x = (s32)(182.04445f * (f32)source->holder->entry->rotation.x) * (tick - start + 1);
                rotation.y = (s32)(182.04445f * (f32)source->holder->entry->rotation.y) * (tick - start + 1);
                rotation.z = (s32)(182.04445f * (f32)source->holder->entry->rotation.z) * (tick - start + 1);
            } else if (tick >= start && tick >= end && end != 0) {
                rotation.x = (s32)(182.04445f * (f32)source->holder->entry->rotation.x) * (end - start + 1);
                rotation.y = (s32)(182.04445f * (f32)source->holder->entry->rotation.y) * (end - start + 1);
                rotation.z = (s32)(182.04445f * (f32)source->holder->entry->rotation.z) * (end - start + 1);
            }
        }
        render_path = render_mode == 0 || (render_mode == 1 && object->handle == 0);
        if (!render_path) {
            s32 mode = -1;
            u16 first = source->holder->entry->first;
            u16 second = source->holder->entry->second;
            if (first != 0 && second != 0) mode = 2;
            else if (first != 0) mode = 0;
            else if (second != 0) mode = 1;
            if (mode != -1) texcoord_translate_tree_forward(object->handle, (s16)first, (s16)second, mode);
        }
    }
    {
        Vec3 translated = constants->translated_90;
        render_matrix_set_identity(matrix);
        direction_to_rotation(&difference, &direction);
        render_matrix_rotate_zyx(matrix, x, y, z);
        render_matrix_transform_point(matrix, &movement, &translated);
        object->position.x += translated.x;
        object->position.y += translated.y;
        object->position.z += translated.z;
    }
    object->angles.x = rotation.x;
    object->angles.y = rotation.y;
    object->angles.z = rotation.z;
}

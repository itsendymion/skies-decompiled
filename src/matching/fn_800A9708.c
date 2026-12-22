typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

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

typedef struct ParticleBurstChildTaskModel {
    u32 pad_00;
    u32 value_04;
    u32 flag_08;
} ParticleBurstChildTaskModel;

typedef struct ParticleBurstChildTaskModelRef {
    ParticleBurstChildTaskModel *model_00;
    void *resource_04;
} ParticleBurstChildTaskModelRef;

typedef struct ParticleBurstChildTaskPayload {
    u8 pad_000[0x1A0];
    s32 active_1A0;
} ParticleBurstChildTaskPayload;

typedef struct ParticleBurstChildTaskParent {
    u8 pad_000[0x50];
    Vec3 color_050;
    u8 pad_05C[0x1D8 - 0x5C];
    ParticleBurstChildTaskPayload *payload_1D8;
} ParticleBurstChildTaskParent;

typedef struct ParticleBurstChildTaskOwner {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x24 - 0x19];
    ParticleBurstChildTaskParent *parent_24;
} ParticleBurstChildTaskOwner;

typedef struct ParticleBurstChildTaskWork {
    u16 *reference_00;
    Vec3 *origin_04;
    Vec3s32 *rotation_08;
    Vec3 offset_0C;
    u8 pad_18[0x24 - 0x18];
    f32 velocity_24;
    u8 pad_28[4];
    f32 acceleration_2C;
    u8 pad_30[4];
    s32 angle_34;
    s32 angular_velocity_38;
    u8 pad_3C[8];
    s32 phase_44;
    s32 fade_in_48;
    s32 lifetime_4C;
    s32 fade_out_50;
    f32 scale_factor_54;
    s32 loop_58;
    ParticleBurstChildTaskModelRef *cached_5C;
    s32 frame_count_60;
    void *frames_64;
    s32 frame_68;
    s32 delay_6C;
    s32 frame_index_70;
} ParticleBurstChildTaskWork;

typedef struct ParticleBurstChildTaskObject {
    u8 pad_000[0x1C];
    f32 scale_01C;
    u8 pad_020[0x38 - 0x20];
    Vec3 position_038;
    Vec3 previous_044;
    Vec3 color_050;
    u8 pad_05C[0x100 - 0x5C];
    ParticleBurstChildTaskModelRef *model_100;
    u8 pad_104[0x176 - 0x104];
    u16 flags_176;
    u8 pad_178[0x25C - 0x178];
    s32 field_25C;
    ParticleBurstChildTaskWork *work_260;
    s32 field_264;
} ParticleBurstChildTaskObject;

typedef struct ParticleBurstChildTaskTask {
    u8 pad_00[8];
    ParticleBurstChildTaskOwner *owner_08;
    u8 pad_0C[0x18 - 0x0C];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 kind_1B;
    u8 pad_1C[8];
    ParticleBurstChildTaskObject *object_24;
} ParticleBurstChildTaskTask;

extern Vec3 particle_burst_child_step_origin;
extern const f32 lbl_80348DE0;
extern const f32 lbl_80348DF0;
extern const f32 lbl_80348E18;
extern const f32 lbl_80348E34;

extern void effect_task_clear_callback(ParticleBurstChildTaskTask *task);
extern u32 pair_table_second_word(void *frames, s32 index, s32 count);
extern void *pair_table_first_word(void *frames, s32 index, s32 count);
extern void point_push_from_origin(Vec3 *point, Vec3 *origin, f32 distance);
extern void camera_angles_copy_masked(Vec3 *position, Vec3 *previous, s32 flags);
extern ParticleBurstChildTaskModelRef *object_texture_list(ParticleBurstChildTaskObject *object);
extern void arena_free_list0(ParticleBurstChildTaskWork *work);
extern void route_object_draw_animated_model(ParticleBurstChildTaskObject *object, void *frame, void *resource);
extern void texture_cache_release_list(ParticleBurstChildTaskModelRef *model, s32 value);
extern void texture_cache_register_list(ParticleBurstChildTaskModelRef *model);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);
extern void render_matrix_transform_point(void *matrix, Vec3 *in, Vec3 *out);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_set_identity(void *matrix);
extern void render_texture_bind_current_list(void *frame);
extern void render_texture_select_list(ParticleBurstChildTaskModelRef *model);

void particle_burst_child_task(ParticleBurstChildTaskTask *task)
{
    ParticleBurstChildTaskObject *object = task->object_24;
    ParticleBurstChildTaskParent *parent;
    ParticleBurstChildTaskWork *work = object->work_260;
    ParticleBurstChildTaskOwner *owner = task->owner_08;
    f32 matrix[0x10];
    Vec3 origin;
    s32 active;
    f32 step;

    if (owner->flags_18 & 0x40) {
        task->state_19 = 0xFF;
    } else {
        parent = owner->parent_24;
    }
    if (task->flags_18 & 0x20) {
        task->state_19 = 0xFF;
    }

    switch (task->state_19) {
    case 0:
        task->kind_1B = 0xFB;
        work->offset_0C.x = object->position_038.x - work->origin_04->x;
        work->offset_0C.y = object->position_038.y - work->origin_04->y;
        work->offset_0C.z = object->position_038.z - work->origin_04->z;
        (*work->reference_00)++;
        if (work->cached_5C != 0) {
            object->model_100 = work->cached_5C;
        } else {
            object->model_100 = object_texture_list(object);
            work->cached_5C = object->model_100;
        }
        if (object->model_100 != 0) {
            texture_cache_register_list(object->model_100);
        }
        if (work->fade_in_48 > 0) {
            object->scale_01C = lbl_80348E34;
        } else {
            object->scale_01C = lbl_80348DF0;
        }
        object->color_050.x = parent->color_050.x;
        object->color_050.y = parent->color_050.y;
        object->color_050.z = parent->color_050.z;
        object->flags_176 &= 0xFF00;
        object->flags_176 |= 1;
        task->state_19 = 1;
    case 1:
        if (object->model_100 != 0) {
            render_texture_select_list(object->model_100);
            if (work->frames_64 != 0) {
                render_texture_bind_current_list(pair_table_first_word(work->frames_64, work->frame_index_70, work->frame_count_60));
            } else {
                render_texture_bind_current_list(0);
            }
        }
        if (work->frame_68 < work->fade_in_48) {
            step = lbl_80348DE0 / (f32)work->fade_in_48;
            object->scale_01C = step * (f32)work->frame_68 + lbl_80348E34;
        } else if (work->frame_68 == work->fade_in_48) {
            object->scale_01C = lbl_80348DF0;
        } else if (work->frame_68 > work->lifetime_4C - work->fade_out_50) {
            object->scale_01C = lbl_80348DE0 / (f32)work->fade_out_50 * (f32)(work->lifetime_4C - work->frame_68) + lbl_80348E34;
        } else if (work->frame_68 == work->lifetime_4C) {
            object->scale_01C = lbl_80348E34;
        }

        if (parent->payload_1D8 != 0) {
            active = parent->payload_1D8->active_1A0;
        } else {
            active = 1;
        }
        if (active == 0) {
            render_matrix_set_identity(matrix);
            render_matrix_rotate_zyx(matrix, work->rotation_08->x, work->rotation_08->y, work->rotation_08->z);
            render_matrix_transform_point(matrix, &work->offset_0C, &object->position_038);
            object->position_038.x = object->position_038.x + work->origin_04->x;
            object->position_038.y = object->position_038.y + work->origin_04->y;
            object->position_038.z = object->position_038.z + work->origin_04->z;
            camera_angles_copy_masked(&object->position_038, &object->previous_044, 3);
            if (work->frames_64 != 0) {
                route_object_draw_animated_model(object, pair_table_first_word(work->frames_64, work->frame_index_70, work->frame_count_60), object->model_100->resource_04);
            } else {
                route_object_draw_animated_model(object, 0, object->model_100->resource_04);
            }
        }

        origin = particle_burst_child_step_origin;
        work->offset_0C.y = work->velocity_24 * angle_cosine_16bit((s32)(lbl_80348E18 * (f32)work->phase_44)) + work->offset_0C.y;
        point_push_from_origin(&work->offset_0C, &origin, work->velocity_24 * angle_sine_16bit((s32)(lbl_80348E18 * (f32)work->phase_44)));
        work->velocity_24 += work->acceleration_2C;
        work->angle_34 += work->angular_velocity_38;

        object->color_050.x += parent->color_050.x * work->scale_factor_54 - parent->color_050.x;
        object->color_050.y += parent->color_050.y * work->scale_factor_54 - parent->color_050.y;
        object->color_050.z += parent->color_050.z * work->scale_factor_54 - parent->color_050.z;
        if (object->color_050.x < 0.0f) {
            object->color_050.x = 0.0f;
        }
        if (object->color_050.y < 0.0f) {
            object->color_050.y = 0.0f;
        }
        if (object->color_050.z < 0.0f) {
            object->color_050.z = 0.0f;
        }

        if (work->delay_6C == 0 && work->frame_index_70 < work->frame_count_60) {
            work->frame_index_70++;
            if (work->frame_index_70 == work->frame_count_60 && work->loop_58 == 1) {
                work->frame_index_70 = 0;
            }
            if (work->frame_index_70 < work->frame_count_60) {
                work->delay_6C = pair_table_second_word(work->frames_64, work->frame_index_70, work->frame_count_60) - 1;
            }
        } else if (work->frame_index_70 != work->frame_count_60) {
            work->delay_6C--;
        }
        if (work->frame_index_70 == work->frame_count_60 && work->frame_index_70 > 0) {
            work->frame_index_70 = work->frame_count_60 - 1;
        }
        if (work->frame_68 == work->lifetime_4C) {
            task->state_19 = 2;
        } else {
            work->frame_68++;
        }
        break;
    case 2:
        (*work->reference_00)--;
        if (*work->reference_00 == 0xFFFF) {
            *work->reference_00 = 0;
        }
    case 0xFF:
        if (object->model_100 != 0 && object->model_100->model_00->flag_08 != 0) {
            texture_cache_release_list(object->model_100, 0);
        }
        if (work != 0) {
            arena_free_list0(work);
        }
        object->field_264 = 0;
        object->work_260 = 0;
        object->field_25C = 0;
        effect_task_clear_callback(task);
        break;
    case 0xFE:
        break;
    }
}

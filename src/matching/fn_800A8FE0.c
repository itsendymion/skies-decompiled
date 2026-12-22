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

typedef struct Smoke2ChildParticleTaskModel {
    u32 pad_00;
    u32 value_04;
    u32 flag_08;
} Smoke2ChildParticleTaskModel;

typedef struct Smoke2ChildParticleTaskModelRef {
    Smoke2ChildParticleTaskModel *model_00;
    void *resource_04;
} Smoke2ChildParticleTaskModelRef;

typedef struct Smoke2ChildParticleTaskPayload {
    u8 pad_000[0x1A0];
    s32 active_1A0;
} Smoke2ChildParticleTaskPayload;

typedef struct Metadata { u8 pad_00[0x44]; s32 tracking_44; } Metadata;
typedef struct Node { u8 pad_00[0x10]; Metadata *metadata_10; } Node;
typedef struct Smoke2ChildParticleTaskParent {
    u8 pad_000[0x50];
    Vec3 color_050;
    u8 pad_05C[0x1C8 - 0x5C];
    Node *node_1C8;
    u8 pad_1CC[0xC];
    Smoke2ChildParticleTaskPayload *payload_1D8;
    u8 pad_1DC[0x30];
    Vec3s32 rotation_20C;
    u8 pad_218[0x34];
    Vec3 origin_24C;
    u8 pad_258[0xC];
    void *field_264;
} Smoke2ChildParticleTaskParent;

typedef struct Smoke2ChildParticleTaskOwner {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x24 - 0x19];
    Smoke2ChildParticleTaskParent *parent_24;
} Smoke2ChildParticleTaskOwner;

typedef struct Smoke2ChildParticleTaskWork {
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
    s32 orbit_angle_3C;
    s32 orbit_velocity_40;
    s32 phase_44;
    s32 fade_in_48;
    s32 lifetime_4C;
    s32 fade_out_50;
    f32 scale_factor_54;
    s32 loop_58;
    Smoke2ChildParticleTaskModelRef *cached_5C;
    s32 frame_count_60;
    void *frames_64;
    s32 frame_68;
    s32 delay_6C;
    s32 frame_index_70;
} Smoke2ChildParticleTaskWork;

typedef struct Smoke2ChildParticleTaskObject {
    u8 pad_000[0x18];
    u32 flags_018;
    f32 scale_01C;
    u8 pad_020[0x18];
    Vec3 position_038;
    Vec3 previous_044;
    Vec3 color_050;
    u8 pad_05C[0x88];
    void *field_0E4;
    u8 pad_0E8[0x18];
    Smoke2ChildParticleTaskModelRef *model_100;
    u8 pad_104[0x6A];
    u16 mode_16E;
    u8 pad_170[6];
    u16 flags_176;
    u8 pad_178[0xC];
    s32 fixed_184;
    u8 pad_188[0x84];
    Vec3s32 rotation_20C;
    u8 pad_218[0x20];
    u16 index_238;
    u8 pad_23A[0x12];
    Vec3 origin_24C;
    u8 pad_258[4];
    s32 field_25C;
    Smoke2ChildParticleTaskWork *work_260;
    s32 field_264;
} Smoke2ChildParticleTaskObject;

typedef struct Smoke2ChildParticleTaskTask {
    u8 pad_00[8];
    Smoke2ChildParticleTaskOwner *owner_08;
    u8 pad_0C[0x18 - 0x0C];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 kind_1B;
    u8 pad_1C[4];
    f32 depth_20;
    Smoke2ChildParticleTaskObject *object_24;
} Smoke2ChildParticleTaskTask;

typedef struct Vec2 { f32 x, y; } Vec2;
extern const char smoke2_child_particle_message[];
extern const f32 lbl_80348DE8, lbl_80348DEC, lbl_80348E3C;
extern Vec3 smoke2_child_origin;
extern void fade_layer_object_shown(Smoke2ChildParticleTaskParent *);
extern void slot_list_clear_slot(void *, u16);
extern void *model_chunk_skip_known_header(void *);
extern f32 model_extent_scaled(s32, void *, Vec3 *);
extern void render_matrix_project_to_screen(void *, Vec3 *, Vec2 *);
extern void render_set_depth_test(s32, s32, s32);
extern void point_rotate_about_xz(Vec3 *, Vec3 *, s32);
extern void debug_print_compiled_out(const char *, ...);
extern const f32 lbl_80348DE0;
extern const f32 lbl_80348DF0;
extern const f32 lbl_80348E18;
extern const f32 lbl_80348E34;

extern void effect_task_clear_callback(Smoke2ChildParticleTaskTask *task);
extern u32 pair_table_second_word(void *frames, s32 index, s32 count);
extern void *pair_table_first_word(void *frames, s32 index, s32 count);
extern void point_push_from_origin(Vec3 *point, Vec3 *origin, f32 distance);
extern void camera_angles_copy_masked(Vec3 *position, Vec3 *previous, s32 flags);
extern Smoke2ChildParticleTaskModelRef *object_texture_list(Smoke2ChildParticleTaskObject *object);
extern void arena_free_list0(Smoke2ChildParticleTaskWork *work);
extern void route_object_draw_animated_model(Smoke2ChildParticleTaskObject *object, void *frame, void *resource);
extern void texture_cache_release_list(Smoke2ChildParticleTaskModelRef *model, s32 value);
extern void texture_cache_register_list(Smoke2ChildParticleTaskModelRef *model);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);
extern void render_matrix_transform_point(void *matrix, Vec3 *in, Vec3 *out);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_set_identity(void *matrix);
extern void render_texture_bind_current_list(void *frame);
extern void render_texture_select_list(Smoke2ChildParticleTaskModelRef *model);

/* Matching-only literal ordering for the shared retail pool at 80348DF0.
 * These helper bodies and the duplicate pool are discarded by the relinker.
 * They do not participate in the smoke task's behavior. */
static f32 order_zero(void) { return 0.0f; }
static f32 order_byte_scale(void) { return 0.003921568859368563f; }
static f32 order_unit_scale(void) { return 1.0010000467300415f; }
static double order_unsigned_bias(void) { return 4503599627370496.0; }

/* Per-frame step of one eff_smoke2 child particle: follows the parent
 * transform, fades its scale in and out, draws it when on screen, moves it
 * (radial push, vertical wave, orbit), animates texture frames and releases
 * itself when its lifetime ends. */
void smoke2_child_particle_task(Smoke2ChildParticleTaskTask *task)
{
    Smoke2ChildParticleTaskObject *object = task->object_24;
    Smoke2ChildParticleTaskParent *parent;
    Smoke2ChildParticleTaskWork *work = object->work_260;
    Smoke2ChildParticleTaskOwner *owner = task->owner_08;
    f32 matrix[0x10];
    Vec3 transformed;
    Vec3 origin;
    Vec2 screen;
    s32 active;
    f32 step;
    f32 radius;
    u32 texture;

    if (owner->flags_18 & 0x40) {
        task->state_19 = 0xFF;
    } else {
        parent = owner->parent_24;
        fade_layer_object_shown(parent);
    }
    if (task->flags_18 & 0x20) {
        task->state_19 = 0xFF;
    }

    switch (task->state_19) {
    /* 0: init, 1: live, 2: lifetime over, 0xFF: release, 0xFE: idle. */
    case 0:
        task->kind_1B = 0xFB;
        object->origin_24C.x = parent->origin_24C.x;
        object->origin_24C.y = parent->origin_24C.y;
        object->origin_24C.z = parent->origin_24C.z;
        object->rotation_20C.x = parent->rotation_20C.x;
        object->rotation_20C.y = parent->rotation_20C.y;
        object->rotation_20C.z = parent->rotation_20C.z;

        work->offset_0C.x = object->position_038.x - object->origin_24C.x;
        work->offset_0C.y = object->position_038.y - object->origin_24C.y;
        work->offset_0C.z = object->position_038.z - object->origin_24C.z;
        (*work->reference_00)++;
        if (work->cached_5C != 0) {
            object->model_100 = work->cached_5C;
        }
        if (work->fade_in_48 > 0) {
            object->scale_01C = lbl_80348E34;
        } else {
            object->scale_01C = lbl_80348DF0;
        }
        object->color_050.x = parent->color_050.x;
        object->color_050.y = parent->color_050.y;
        object->color_050.z = parent->color_050.z;
        object->flags_018 |= 0x1000;
        object->flags_176 = 3;
        object->mode_16E = 1;
        task->state_19 = 1;
    case 1:
        if (parent->node_1C8->metadata_10->tracking_44 <= -1) {
            object->origin_24C.x = parent->origin_24C.x;
            object->origin_24C.y = parent->origin_24C.y;
            object->origin_24C.z = parent->origin_24C.z;
            object->rotation_20C.x = parent->rotation_20C.x;
            object->rotation_20C.y = parent->rotation_20C.y;
            object->rotation_20C.z = parent->rotation_20C.z;
        }
        if (object->model_100 != 0) {
            render_texture_select_list(object->model_100);
            if (work->frames_64 != 0) {
                texture = (u32)pair_table_first_word(work->frames_64, work->frame_index_70, work->frame_count_60);
                /* Out of range: "eff_smoke2: Texture No.%d not found.". */
                if (texture < (u32)object->model_100->resource_04) {
                    render_texture_bind_current_list((void *)texture);
                } else {
                    debug_print_compiled_out(smoke2_child_particle_message, texture);
                }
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
            if (object->fixed_184 == 0) {
                render_matrix_set_identity(matrix);
                render_matrix_rotate_zyx(matrix, object->rotation_20C.x, object->rotation_20C.y, object->rotation_20C.z);
                render_matrix_transform_point(matrix, &work->offset_0C, &object->position_038);
                object->position_038.x = object->position_038.x + object->origin_24C.x;
                object->position_038.y = object->position_038.y + object->origin_24C.y;
                object->position_038.z = object->position_038.z + object->origin_24C.z;
            }
            radius = model_extent_scaled(7, model_chunk_skip_known_header(object->field_0E4), &object->color_050);
            render_matrix_project_to_screen(0, &object->position_038, &screen);
            render_matrix_transform_point(0, &object->position_038, &transformed);
            task->depth_20 = lbl_80348E3C + transformed.z;
            /* Draw only when inside the 640x480 screen plus the radius margin. */
            if (screen.x < lbl_80348DE8 + radius && screen.x > -radius &&
                screen.y < lbl_80348DEC + radius && screen.y > -radius) {
                render_set_depth_test(1, 3, 0);
                if (work->frames_64 != 0) {
                    route_object_draw_animated_model(object, pair_table_first_word(work->frames_64, work->frame_index_70, work->frame_count_60), object->model_100->resource_04);
                } else {
                    route_object_draw_animated_model(object, 0, object->model_100->resource_04);
                }
                render_set_depth_test(1, 3, 1);
            }
        }

        origin = smoke2_child_origin;
        work->offset_0C.y = work->velocity_24 * angle_cosine_16bit((s32)(lbl_80348E18 * (f32)work->phase_44)) + work->offset_0C.y;
        point_push_from_origin(&work->offset_0C, &origin, work->velocity_24 * angle_sine_16bit((s32)(lbl_80348E18 * (f32)work->phase_44)));
        work->velocity_24 += work->acceleration_2C;
        point_rotate_about_xz(&work->offset_0C, &origin, work->orbit_angle_3C);
        work->orbit_angle_3C += work->orbit_velocity_40;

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
        slot_list_clear_slot(parent->field_264, object->index_238);
    case 0xFF:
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

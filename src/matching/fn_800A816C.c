typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Angles {
    s32 x, y, z;
} Angles;

typedef struct Task Task;
typedef struct Object Object;

typedef struct Node {
    u8 pad_00[0x18];
    u8 flags_18;
} Node;

struct Task {
    u8 pad_00[0x08];
    Node *node_08;
    u8 pad_0C[0x18 - 0x0C];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 timer_1B;
    u8 pad_1C[4];
    f32 projected_20;
    Object *owner_24;
};

typedef struct Entry {
    s32 kind_00;
    u8 pad_04[0x10 - 0x04];
    s32 value_10;
    u8 pad_14[4];
    u32 flags_18;
    u8 pad_1C[0x48 - 0x1C];
    u32 render_mode_48;
    u32 mode_4C;
    u32 flag_50;
    u32 transform_54;
    u32 animation_gate_58;
    u8 pad_5C[0x6C - 0x5C];
    u32 frame_limit_6C;
    u8 pad_70[0xC4 - 0x70];
    s32 delta_x_C4;
    s32 delta_y_C8;
    u8 pad_CC[4];
    f32 speed_D0;
} Entry;

typedef struct Context {
    u8 pad_00[0x10];
    Entry *entry_10;
} Context;

typedef struct Payload {
    u8 pad_000[0x1A0];
    u32 active_1A0;
} Payload;

typedef struct ResourceData {
    u8 pad_00[8];
    void *data_08;
} ResourceData;

typedef struct Resource {
    ResourceData *inner_00;
    u32 count_04;
} Resource;

typedef struct Work {
    Task *source_task_00;
    s32 field_04;
    void *cached_08;
    s32 count_0C;
    void *table_10;
    u32 frame_14;
    u32 limit_18;
    s32 index_1C;
    f32 x_20;
    f32 y_24;
} Work;

struct Object {
    u8 pad_000[0x18];
    u32 flags_018;
    f32 scale_01C;
    u8 pad_020[0x2C - 0x20];
    u32 context_value_02C;
    s32 field_030;
    s32 field_034;
    Vec3 vector_038;
    Angles vector_044;
    Vec3 vector_050;
    f32 scale_x_05C;
    f32 scale_y_060;
    u8 pad_064[0xE4 - 0x64];
    void *handle_0E4;
    Resource *resource_0E8;
    u8 pad_0EC[0x100 - 0xEC];
    Resource *resource_100;
    u8 pad_104[0x176 - 0x104];
    u16 flags_176;
    u8 pad_178[0x18C - 0x178];
    f32 frame_18C;
    f32 step_190;
    u8 pad_194[4];
    s32 done_198;
    u32 value_19C;
    u8 pad_1A0[0x1C8 - 0x1A0];
    Context *context_1C8;
    u8 pad_1CC[0x1D8 - 0x1CC];
    Payload *payload_1D8;
    u8 pad_1DC[0x208 - 0x1DC];
    s16 angle_x_208;
    s16 angle_y_20A;
    Angles vector_20C;
    u8 pad_218[5];
    u8 state_21D;
    u8 pad_21E[0x232 - 0x21E];
    u16 refs_232;
    u8 pad_234[4];
    u16 field_238;
    u8 pad_23A[0x25C - 0x23A];
    Task *parent_task_25C;
    Work *work_260;
    void *list_264;
};

typedef struct RenderParams {
    f32 x_00;
    f32 y_04;
    u16 table_value_08;
    u8 pad_0A[2];
    s32 mode_0C;
    s32 flag_10;
    u8 intensity_14;
    u8 pad_15[3];
    s16 angle_x_18;
    s16 angle_y_1A;
    void *resource_1C;
} RenderParams;

typedef struct RenderContext {
    u8 pad_00[0x1C];
    s32 x_1C;
    s32 y_20;
    u32 value_24;
} RenderContext;

extern const f32 lbl_80348DE0;
extern const f32 lbl_80348DE4;
extern const f32 lbl_80348DF0;
extern const f32 lbl_80348DF8;
extern const f32 lbl_80348E34;
extern const f32 lbl_80348E38;
extern const f32 lbl_80348E3C;
extern s32 object_draw_cull_off;
extern double __fabs(double value);

extern void *object_texture_list(Object *object);
extern void texture_cache_register_list(void *resource);
extern void effect_motion_start(Object *object, s32 mode, f32 speed);
extern void effect_chunk_select(Object *object, s32 mode);
extern void model_effect_place_particle(Object *object, Work *work);
extern void render_matrix_transform_point(void *matrix, Vec3 *input, Vec3 *output);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void *pair_table_first_word(void *table, s32 index, s32 count);
extern void draw_context_init_default(RenderContext *context);
extern void draw_context_push(RenderContext *context);
extern void render_set_clamped_wrap(s32 mode);
extern void effect_sprite_draw_facing(RenderParams *params, Vec3 *position, u32 resource, Vec3 *vector, u16 flags,
                        s32 mode);
extern void draw_context_pop(s32 mode);
extern void arena_free_list0(void *resource);
extern void render_matrix_set_identity(void *matrix);
extern void camera_angles_copy_masked(Vec3 *position, Angles *vector, s32 mode);
extern void render_texture_select_list(void *resource);
extern void render_texture_bind_current_list(void *resource);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void matrix_rotation_angles_yxz(void *matrix, Angles *vector);
extern void effect_object_draw_offset(Object *object, s32 index, u32 resource);
extern Object *actor_script_target(Object *object);
extern void slot_list_clear_slot(void *list, u16 index);
extern void texture_cache_release_list(void *resource, s32 mode);
extern void effect_task_clear_callback(Task *task);

void particle_effect_task(Task *task)
{
    Object *object = task->owner_24;
    Work *work = object->work_260;

    if ((task->node_08->flags_18 & 0x40) != 0) {
        task->state_19 = 0xFF;
    }
    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xFF;
    }

    switch (task->state_19) {
    case 0:
        task->timer_1B = 0xFB;
        if (work->cached_08 != 0) {
            object->resource_100 = work->cached_08;
        } else {
            object->resource_100 = object_texture_list(object);
            work->cached_08 = object->resource_100;
        }
        if (object->resource_100 != 0) {
            texture_cache_register_list(object->resource_100);
        }
        object->vector_050.x = work->source_task_00->owner_24->vector_050.x;
        object->vector_050.y = work->source_task_00->owner_24->vector_050.y;
        object->vector_050.z = work->source_task_00->owner_24->vector_050.z;
        object->vector_044.x = object->vector_044.y = object->vector_044.z = 0;
        object->angle_x_208 = object->angle_y_20A = 0;
        object->flags_018 |= 0x1000;
        effect_motion_start(object, 0, work->source_task_00->owner_24->context_1C8->entry_10->speed_D0);
        effect_chunk_select(object, 1);
        object->flags_176 &= 0xFF00;
        if (work->source_task_00->owner_24->context_1C8->entry_10->flag_50 == 0) {
            object->flags_176 |= 3;
        }
        if (work->source_task_00->owner_24->context_1C8->entry_10->mode_4C != 0) {
            object->field_030 = 8;
            object->field_034 = 10;
        }
        {
            s32 value =
                object->context_1C8->entry_10->kind_00 > 3 ? object->context_1C8->entry_10->value_10 : 0;
            if (value >= 0) {
                task->projected_20 = lbl_80348E38 + (f32)value;
            }
        }
        task->state_19 = 1;
        /* fall through */
    case 1:
        if (work->source_task_00->state_19 == 1) {
            task->state_19 = 2;
        }
        model_effect_place_particle(object, work);
        if ((object->context_1C8->entry_10->kind_00 > 3 ? object->context_1C8->entry_10->value_10 : 0) == 0) {
            Vec3 projected;
            render_matrix_transform_point(0, &object->vector_038, &projected);
            task->projected_20 = lbl_80348E3C + projected.z;
        }
        if ((work->source_task_00->owner_24->payload_1D8 != 0
                 ? (s32)work->source_task_00->owner_24->payload_1D8->active_1A0
                 : 1) == 0) {
            s32 render_path = work->source_task_00->owner_24->context_1C8->entry_10->render_mode_48 == 0 ||
                              (work->source_task_00->owner_24->context_1C8->entry_10->render_mode_48 == 1 &&
                               object->handle_0E4 == 0);
            if (render_path) {
                if (object->resource_100 != 0) {
                    RenderParams *render;
                    RenderContext context;

                    object->angle_x_208 +=
                        (s16)work->source_task_00->owner_24->context_1C8->entry_10->delta_x_C4;
                    object->angle_y_20A +=
                        (s16)work->source_task_00->owner_24->context_1C8->entry_10->delta_y_C8;
                    if (object->angle_x_208 < -255)
                        object->angle_x_208 += 510;
                    if (object->angle_x_208 > 255)
                        object->angle_x_208 -= 510;
                    if (object->angle_y_20A < -255)
                        object->angle_y_20A += 510;
                    if (object->angle_y_20A > 255)
                        object->angle_y_20A -= 510;

                    render = arena_allocate_counted_list0(1, 0x20);
                    render->x_00 = object->vector_050.x;
                    render->y_04 = object->vector_050.y;
                    if (lbl_80348DF0 != object->scale_x_05C)
                        render->x_00 *= object->scale_x_05C;
                    if (lbl_80348DF0 != object->scale_y_060)
                        render->y_04 *= object->scale_y_060;
                    render->angle_x_18 = object->angle_x_208;
                    render->angle_y_1A = object->angle_y_20A;
                    if (work->table_10 != 0) {
                        render->table_value_08 =
                            (u16)(u32)pair_table_first_word(work->table_10, work->index_1C, work->count_0C);
                    } else {
                        render->table_value_08 = 0;
                    }
                    render->intensity_14 = (u8)(lbl_80348DE4 * (lbl_80348DE0 + object->scale_01C));
                    render->mode_0C = 0;
                    render->flag_10 = 0;
                    render->resource_1C = object->resource_100;
                    draw_context_init_default(&context);
                    if (work->source_task_00->owner_24->context_1C8->entry_10->mode_4C != 0) {
                        context.x_1C = 8;
                        context.y_20 = 10;
                    }
                    context.value_24 = object->context_value_02C;
                    draw_context_push(&context);
                    render_set_clamped_wrap(0);
                    if ((object->context_1C8->entry_10->flags_18 & 0x80000) != 0) {
                        effect_sprite_draw_facing(render, &object->vector_038, (u32)object->vector_044.z,
                                    &object->vector_050, object->flags_176, 1);
                    } else {
                        effect_sprite_draw_facing(render, &object->vector_038, (u32)object->vector_044.z,
                                    &object->vector_050, object->flags_176, 0);
                    }

                    if (object->resource_0E8 != 0) {
                        object->frame_18C += object->step_190;
                        if (lbl_80348DF0 > object->step_190) {
                            if (lbl_80348DF0 > object->frame_18C) {
                                object->done_198 = 1;
                                object->frame_18C = (f32)object->resource_0E8->count_04 - lbl_80348DE0;
                            }
                        } else if (object->frame_18C > (f32)object->resource_0E8->count_04 - lbl_80348DE0) {
                            object->done_198 = 1;
                            object->frame_18C = lbl_80348DF0;
                        }
                    }
                    draw_context_pop(0);
                    if (render != 0)
                        arena_free_list0(render);
                }
            } else {
                s32 saved_x;
                s32 saved_y;
                s32 saved_z;
                s32 saved_global;
                u32 resource;
                u8 matrix[0x40];

                if (work->source_task_00->owner_24->context_1C8->entry_10->transform_54 == 1) {
                    render_matrix_set_identity(matrix);
                    camera_angles_copy_masked(&object->vector_038, &object->vector_044, 3);
                }
                if (object->resource_100 != 0) {
                    render_texture_select_list(object->resource_100);
                    if (work->table_10 != 0) {
                        render_texture_bind_current_list(pair_table_first_word(work->table_10, work->index_1C, work->count_0C));
                    } else {
                        render_texture_bind_current_list(0);
                    }
                }
                saved_x = object->vector_044.x;
                saved_y = object->vector_044.y;
                saved_z = object->vector_044.z;
                render_matrix_set_identity(matrix);
                if (work->source_task_00->owner_24->context_1C8->entry_10->transform_54 == 0)
                    render_matrix_rotate_zyx(matrix, work->source_task_00->owner_24->vector_20C.x,
                                work->source_task_00->owner_24->vector_20C.y,
                                work->source_task_00->owner_24->vector_20C.z);
                render_matrix_rotate_yxz(matrix, object->vector_044.x, object->vector_044.y, object->vector_044.z);
                matrix_rotation_angles_yxz(matrix, &object->vector_044);
                saved_global = object_draw_cull_off;
                object_draw_cull_off = 1;
                if (object->resource_100 != 0) {
                    resource = object->resource_100->count_04;
                } else {
                    resource = 0;
                }
                if (work->table_10 != 0) {
                    effect_object_draw_offset(object, (s32)pair_table_first_word(work->table_10, work->index_1C, work->count_0C),
                                resource);
                } else {
                    effect_object_draw_offset(object, 0, resource);
                }
                object_draw_cull_off = saved_global;
                object->vector_044.x = saved_x;
                object->vector_044.y = saved_y;
                object->vector_044.z = saved_z;
            }
        }
        if (work->frame_14 > work->source_task_00->owner_24->context_1C8->entry_10->frame_limit_6C &&
            lbl_80348E34 == object->scale_01C) {
            task->state_19 = 2;
        } else {
            work->frame_14++;
        }
        if (work->source_task_00->owner_24->context_1C8->entry_10->animation_gate_58 == 0 &&
            object->resource_0E8 != 0 && object->state_21D != 3) {
            if (object->state_21D == 1)
                object->frame_18C = lbl_80348DF0;
            else if (object->state_21D == 2)
                object->frame_18C = (f32)object->resource_0E8->count_04 - lbl_80348DE0;
            if (lbl_80348DF0 < object->step_190) {
                if (object->frame_18C >= (f32)object->resource_0E8->count_04 - lbl_80348DF8) {
                    object->step_190 = lbl_80348DF0;
                    object->state_21D = 3;
                } else if (object->frame_18C + object->step_190 >
                           (f32)object->resource_0E8->count_04 - lbl_80348DE0) {
                    object->state_21D = 2;
                }
            } else if (object->frame_18C < __fabs(object->step_190)) {
                if (lbl_80348DF0 != object->frame_18C)
                    object->state_21D = 1;
                else {
                    object->step_190 = lbl_80348DF0;
                    object->state_21D = 3;
                }
            } else if (object->frame_18C + object->step_190 < lbl_80348DF0) {
                object->state_21D = 1;
            }
        }
        {
            Object *peer = actor_script_target(work->source_task_00->owner_24);
            peer->frame_18C = object->frame_18C;
            peer->step_190 = object->step_190;
            peer->value_19C = object->value_19C;
            peer->done_198 = object->done_198;
        }
        break;
    case 2:
        work->source_task_00->owner_24->refs_232--;
        if (work->source_task_00->owner_24->refs_232 == 0xFFFF)
            work->source_task_00->owner_24->refs_232 = 0;
        slot_list_clear_slot(work->source_task_00->owner_24->list_264, object->field_238);
        /* fall through */
    case 0xFF:
        if (object->resource_100 != 0 && object->resource_100->inner_00->data_08 != 0) {
            texture_cache_release_list(object->resource_100, 0);
        }
        if (work != 0)
            arena_free_list0(work);
        object->list_264 = 0;
        object->work_260 = 0;
        object->parent_task_25C = 0;
        effect_task_clear_callback(task);
        break;
    case 254: /* no update in this state */
    default:
        break;
    }
}

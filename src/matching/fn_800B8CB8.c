typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#pragma fp_contract on

typedef struct ChildParticleTaskCulledVec3 {
    f32 x;
    f32 y;
    f32 z;
} ChildParticleTaskCulledVec3;

typedef struct ChildParticleTaskCulledAngles {
    s32 x;
    s32 y;
    s32 z;
} ChildParticleTaskCulledAngles;

typedef struct ChildParticleTaskCulledVec2 {
    f32 x;
    f32 y;
} ChildParticleTaskCulledVec2;

typedef struct ChildParticleTaskCulledBlend {
    f32 fade;
    u32 rest[3];
} ChildParticleTaskCulledBlend;

typedef struct ChildParticleTaskCulledSlotList {
    void **slots;
    u32 count;
} ChildParticleTaskCulledSlotList;

typedef struct ChildParticleTaskCulledData {
    u8 pad_00[0x44];
    s32 refresh;
    u8 pad_48[0x1C];
    u32 mode;
    u8 pad_68[0x08];
    u32 scale_local;
    f32 local_x;
    f32 local_z;
    u8 pad_7c[0x28];
    s32 delay;
    u8 pad_a8[0x18];
    f32 variation;
    u8 pad_c4[0x04];
    u32 random_angle;
    f32 angle;
} ChildParticleTaskCulledData;

typedef struct ChildParticleTaskCulledController {
    u8 pad_00[0x10];
    ChildParticleTaskCulledData *data;
} ChildParticleTaskCulledController;

typedef struct ChildParticleTaskCulledRelation {
    u8 pad_000[0x1A0];
    s32 mode;
} ChildParticleTaskCulledRelation;

typedef struct ChildParticleTaskCulledPayload {
    ChildParticleTaskCulledVec3 position;
    u8 pad_0c[0x04];
    s32 rotation;
    u8 pad_14[0x04];
    ChildParticleTaskCulledAngles orientation;
    f32 speed;
    f32 acceleration;
    s32 angular_speed;
    s16 tick;
    s16 frame_delay;
    s32 frame;
    f32 matrix[16];
    f32 radius;
    f32 radius_delta;
} ChildParticleTaskCulledPayload;

typedef struct ChildParticleTaskCulledParentPayload {
    u32 flags;
    u8 pad_04[0x08];
    s32 angular_accel;
    u8 pad_10[0x04];
    s16 fade_in;
    s16 duration;
    s16 fade_out;
    s16 mode;
    f32 fade_in_step;
    f32 fade_out_step;
    f32 radius_factor;
    s32 frame_count;
    void **frames;
    f32 vertical_factor;
    f32 radial_factor;
    u8 pad_38[0x88];
    f32 matrix[16];
} ChildParticleTaskCulledParentPayload;

typedef struct ChildParticleTaskCulledObject {
    u8 pad_000[0x18];
    u32 flags;
    ChildParticleTaskCulledBlend blend;
    u8 pad_02c[0x0C];
    ChildParticleTaskCulledVec3 position;
    ChildParticleTaskCulledAngles orientation;
    ChildParticleTaskCulledVec3 scale;
    ChildParticleTaskCulledVec3 scale_delta;
    u8 pad_068[0x80];
    void *resource_e8;
    void *resource_ec;
    u8 pad_0f0[0x10];
    u32 word_100;
    u8 pad_104[0x72];
    u16 half_176;
    u8 pad_178[0x0C];
    s32 position_mode;
    u8 pad_188[0x04];
    f32 resource_progress;
    f32 resource_rate;
    u8 pad_194[0x08];
    s32 resource_state;
    u8 pad_1a0[0x28];
    ChildParticleTaskCulledController *controller;
    u8 pad_1cc[0x0C];
    ChildParticleTaskCulledRelation *relation;
    u8 pad_1dc[0x20];
    s16 delay;
    s16 completed;
    u8 pad_200[0x0C];
    ChildParticleTaskCulledVec3 vector_20c;
    u8 pad_218[0x20];
    u16 slot;
    u8 pad_23a[0x12];
    ChildParticleTaskCulledVec3 offset;
    u8 pad_258[0x04];
    void *pending;
    void *payload;
    ChildParticleTaskCulledSlotList *list;
} ChildParticleTaskCulledObject;

typedef struct ChildParticleTaskCulledTask ChildParticleTaskCulledTask;

struct ChildParticleTaskCulledTask {
    u32 word_00;
    u8 pad_04[0x04];
    ChildParticleTaskCulledTask *parent;
    u8 pad_0c[0x0C];
    u8 flags;
    u8 state;
    u8 pad_1a;
    u8 byte_1b;
    u8 pad_1c[0x08];
    ChildParticleTaskCulledObject *object;
};

typedef struct ChildParticleTaskCulledView {
    u8 pad_00[0x18];
    f32 scale_18;
} ChildParticleTaskCulledView;

typedef f32 Fn800B8CB8Matrix[4][4];

extern ChildParticleTaskCulledVec3 culled_child_particle_pivot;
extern ChildParticleTaskCulledView camera_projection;

extern u32 game_rand(void);
extern void *memcpy(void *destination, const void *source, u32 length);
extern void render_matrix_transform_point(const void *matrix, const void *source, void *destination);
extern void render_matrix_project_to_screen(void *camera, const ChildParticleTaskCulledVec3 *position, ChildParticleTaskCulledVec2 *projected);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_copy(void *source, void *destination);
extern void render_matrix_clear_translation(void *matrix);
extern void render_matrix_pop(void);
extern void render_matrix_copy_current_out(Fn800B8CB8Matrix matrix);
extern void render_matrix_transform_direction(Fn800B8CB8Matrix matrix, const ChildParticleTaskCulledVec3 *source, ChildParticleTaskCulledVec3 *destination);
extern void render_matrix_get_translation(Fn800B8CB8Matrix matrix, ChildParticleTaskCulledVec3 *output);
extern void attached_particle_place_draw(ChildParticleTaskCulledObject *self, ChildParticleTaskCulledObject *parent);
extern int point_push_from_centre(ChildParticleTaskCulledVec3 *point, ChildParticleTaskCulledVec3 *center, f32 distance, s32 planar);
extern f32 angle_sine_16bit(s32 angle);
extern f32 angle_cosine_16bit(s32 angle);
/* Retail callers also pass the frame count in r5; pair_table_second_word ignores it. */
extern void *pair_table_second_word(void **frames, int frame, s32 count);
extern void arena_free_list0(void *payload);
extern void slot_list_clear_slot(ChildParticleTaskCulledSlotList *list, int slot);
extern void effect_task_clear_callback(u32 *word);
extern void draw_context_pop(int value);
extern double __fabs(double);

void child_particle_task_culled(ChildParticleTaskCulledTask *task)
{
    ChildParticleTaskCulledData *d;
    ChildParticleTaskCulledTask *parent_task;
    ChildParticleTaskCulledObject *o;
    ChildParticleTaskCulledObject *p;
    ChildParticleTaskCulledParentPayload *b;
    ChildParticleTaskCulledPayload *a;
    int completed;
    f32 dx;
    f32 dz;

    o = task->object;
    d = o->controller->data;
    a = (ChildParticleTaskCulledPayload *)o->payload;
    parent_task = task->parent;
    completed = 0;
    /* Retail leaves p/b unset on the two forced-exit paths
       */
    if (task->flags & 0x20) {
        task->state = 255;
    } else if (parent_task->flags & 0x40) {
        if (task->state == 3) {
            task->state = 5;
        } else {
            task->state = 255;
        }
    } else {
        p = parent_task->object;
        b = (ChildParticleTaskCulledParentPayload *)p->payload;
    }

    switch (task->state) {
    case 0:
        task->byte_1b = 251;
        o->word_100 = p->word_100;
        o->half_176 = p->half_176;
        o->flags |= 0x1000;
        task->state = 6;
    case 6:
        memcpy(a->matrix, b->matrix, 64);
        a->position = o->position;
        o->offset = p->offset;
        o->vector_20c = p->vector_20c;
        if (b->mode == 3) {
            a->orientation = p->orientation;
        }
        o->scale = p->scale;
        o->blend = p->blend;
        a->radius_delta = (b->radius_factor - 1.0f) * a->radius;
        {
            f32 variation = d->variation;

            if (variation >= 0.001f) {
                f32 fraction = (f32)(s32)game_rand() * (1.0f / 32768.0f);
                f32 factor = (variation - 1.0f) * fraction + 1.0f;

                o->scale.x *= factor;
                o->scale.y *= factor;
                o->scale.z *= factor;
                a->radius *= factor;
            }
        }
        if (b->fade_in > 0) {
            o->blend.fade = -1.0f;
        } else {
            o->blend.fade = 0.0f;
        }
        o->delay = d->delay;
        if (d->random_angle) {
            o->orientation.z = (s32)(65536.0f * ((f32)(s32)game_rand() * (1.0f / 32768.0f)));
        } else {
            o->orientation.z = (s32)(182.04444885253906f * d->angle);
        }
        if (p->resource_e8) {
            o->resource_e8 = p->resource_e8;
            o->resource_progress = 0;
            o->resource_rate = p->resource_rate;
            o->resource_state = 1;
        }
        if (p->resource_ec) {
            o->resource_ec = p->resource_ec;
        }
        task->state = 1;
    case 1:
        if (d->refresh <= -1) {
            memcpy(a->matrix, b->matrix, 64);
            o->offset = p->offset;
            o->vector_20c = p->vector_20c;
            if (b->mode == 3) {
                a->orientation = p->orientation;
            }
        }
        if (a->tick < b->fade_in) {
            o->blend.fade = b->fade_in_step * (f32)a->tick + -1.0f;
        } else if (a->tick == b->fade_in) {
            o->blend.fade = 0;
        } else if (a->tick > b->duration - b->fade_out) {
            o->blend.fade = b->fade_out_step * (f32)(b->duration - a->tick) + -1.0f;
        } else if (a->tick == b->duration) {
            o->blend.fade = -1.0f;
        }
        if ((p->relation ? p->relation->mode : 1) == 0) {
            if (o->position_mode == 0) {
                ChildParticleTaskCulledVec3 local = a->position;

                if (d->scale_local) {
                    local.x *= d->local_x;
                    local.z *= d->local_z;
                }
                render_matrix_push();
                light_bank1_to_view_space();
                light_bank2_to_view_space();
                render_matrix_copy(0, a->matrix);
                render_matrix_clear_translation(0);
                render_matrix_transform_point(0, &local, &o->position);
                render_matrix_pop();
                o->position.x += o->offset.x;
                o->position.y += o->offset.y;
                o->position.z += o->offset.z;
            }
            if (o->delay == 0) {
                Fn800B8CB8Matrix view;
                ChildParticleTaskCulledVec3 camera_space;
                ChildParticleTaskCulledVec3 origin;
                ChildParticleTaskCulledVec2 projected;
                f32 depth;
                f32 extent;

                render_matrix_copy_current_out(view);
                render_matrix_transform_direction(view, &o->position, &camera_space);
                render_matrix_get_translation(view, &origin);
                depth = camera_space.z + origin.z;
                extent = 0.2f * (camera_projection.scale_18 * (a->radius * (1.0f / depth)));
                render_matrix_project_to_screen(0, &o->position, &projected);
                if (projected.x < 640.0f + extent && projected.x > -extent &&
                    projected.y < 480.0f + extent && projected.y > -extent && depth >= 0.0f) {
                    attached_particle_place_draw(o, p);
                }
            }
        }
        {
            ChildParticleTaskCulledVec3 pivot = culled_child_particle_pivot;
            /* Unset when the radial step is below 0.001 (retail bug). */
            int result;
            f32 step;
            s32 angle;

            a->position.y = a->speed * b->vertical_factor + a->position.y;
            step = a->speed * b->radial_factor;
            if (__fabs(step) >= (double)0.001f) {
                if (d->mode == 0 || d->mode == 4) {
                    result = point_push_from_centre(&a->position, &pivot, step, 0);
                } else {
                    pivot.y = a->position.y;
                    result = point_push_from_centre(&a->position, &pivot, step, 1);
                }
            }
            a->speed += a->acceleration;
            angle = a->angular_speed;
            if ((angle != 0 || b->angular_accel != 0) && result) {
                dx = a->position.x - pivot.x;
                dz = a->position.z - pivot.z;
                if (dx || dz) {
                    f32 s = angle_sine_16bit(angle);
                    f32 c = angle_cosine_16bit(angle);

                    a->position.x = dx * c - dz * s;
                    a->position.z = dx * s + dz * c;
                    a->position.x += pivot.x;
                    a->position.z += pivot.z;
                }
                a->rotation -= a->angular_speed;
                a->angular_speed += b->angular_accel;
            }
        }
        o->scale.x += p->scale_delta.x;
        o->scale.y += p->scale_delta.y;
        o->scale.z += p->scale_delta.z;
        a->radius += a->radius_delta;
        if (o->scale.x < 0) {
            o->scale.x = 0;
        }
        if (o->scale.y < 0) {
            o->scale.y = 0;
        }
        if (o->scale.z < 0) {
            o->scale.z = 0;
        }
        if (!o->scale.x && !o->scale.y && !o->scale.z) {
            task->state = 4;
            break;
        }
        if ((b->flags & 4) && o->delay == 0) {
            if (a->frame_delay == 0 && a->frame < b->frame_count) {
                ++a->frame;
                if (a->frame == b->frame_count && (b->flags & 1)) {
                    a->frame = 0;
                }
                if (a->frame < b->frame_count) {
                    a->frame_delay =
                        (s32)pair_table_second_word(b->frames, a->frame, b->frame_count) - 1;
                }
            } else if (a->frame != b->frame_count) {
                --a->frame_delay;
            }
            if (a->frame == b->frame_count && a->frame > 0) {
                a->frame = b->frame_count - 1;
            }
        }
        if (a->tick == b->duration) {
            if (parent_task->state != 1) {
                task->state = 4;
                break;
            }
            task->state = 2;
            break;
        }
        if (o->delay == 0) {
            ++a->tick;
        } else {
            --o->delay;
        }
        break;
    case 4:
        if (a) {
            arena_free_list0(a);
        }
        o->list = 0;
        o->payload = 0;
        o->pending = 0;
        task->state = 3;
        break;
    case 2:
        slot_list_clear_slot(p->list, o->slot);
    case 255:
        if (a) {
            arena_free_list0(a);
        }
        o->list = 0;
        o->payload = 0;
        o->pending = 0;
        task->state = 5;
    case 5:
        effect_task_clear_callback(&task->word_00);
        completed = 1;
        break;
    case 254:
        break;
    default:
        if (parent_task->state == 1) {
            slot_list_clear_slot(p->list, o->slot);
            task->state = 5;
        }
        break;
    }
    if (b && !completed) {
        ++p->completed;
    }
    if (b && p->completed == p->list->count && (b->flags & 2)) {
        draw_context_pop(0);
    }
}

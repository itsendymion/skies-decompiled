typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Fn8009BED8Config {
    u32 kind_00;
    u8 pad_04[0x20];
    u32 argument_24;
    s32 x_28;
    s32 y_2C;
    s32 z_30;
    u32 duration_34;
} Fn8009BED8Config;

typedef struct Fn8009BED8Resource {
    u8 pad_00[0x10];
    Fn8009BED8Config *config_10;
    u8 pad_14[0x30];
    Vec3 base_44;
} Fn8009BED8Resource;

typedef struct Fn8009BED8Attach {
    u8 pad_00[0x14];
    s16 field_14;
    u8 pad_16[2];
    Vec3 *target_18;
} Fn8009BED8Attach;

typedef struct Fn8009BED8Object {
    u8 pad_000[0x38];
    Vec3 position_38;
    u32 rotation_44;
    u32 rotation_48;
    u32 rotation_4C;
    u8 pad_050[0x130];
    s32 timer_180;
    u8 pad_184[0x38];
    Fn8009BED8Attach *attach_1BC;
    u8 pad_1C0[8];
    Fn8009BED8Resource *resource_1C8;
} Fn8009BED8Object;

typedef struct Fn8009BED8Task {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    Fn8009BED8Object *object_24;
} Fn8009BED8Task;

typedef struct Fn8009BED8Record {
    u8 pad_00[8];
    u32 state_08;
} Fn8009BED8Record;

extern s32 route_object_shown(Fn8009BED8Object *object);
extern Fn8009BED8Record *field_record_find_first(s32 kind, u32 argument);
extern void object_textures_register(Fn8009BED8Object *object);
extern void route_task_release_models(Fn8009BED8Task *task);
extern void route_object_draw_plain_wrapped(Fn8009BED8Object *object);
extern void collision_list_update_world(Fn8009BED8Attach *attach);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_zyx(void *matrix, u32 x, u32 y, u32 z);
extern void render_matrix_transform_point(void *matrix, Vec3 *in, Vec3 *out);
extern void render_matrix_pop(void);

static inline void place_object(Fn8009BED8Object *object, Vec3 *offset, Vec3 *rotated)
{
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_rotate_zyx(0, object->rotation_44, object->rotation_48, object->rotation_4C);
    render_matrix_transform_point(0, offset, rotated);
    render_matrix_pop();
    object->position_38.x = object->resource_1C8->base_44.x + rotated->x;
    object->position_38.y = object->resource_1C8->base_44.y + rotated->y;
    object->position_38.z = object->resource_1C8->base_44.z + rotated->z;
}

static inline void sync_attach(Fn8009BED8Object *object)
{
    if (object->attach_1BC != 0) {
        object->attach_1BC->target_18->x = object->position_38.x;
        object->attach_1BC->target_18->y = object->position_38.y;
        object->attach_1BC->target_18->z = object->position_38.z;
        collision_list_update_world(object->attach_1BC);
        object->attach_1BC->field_14 = 0;
    }
}

void sliding_object_task(Fn8009BED8Task *task)
{
    Fn8009BED8Object *object = task->object_24;
    Fn8009BED8Config *config;
    Fn8009BED8Record *record;
    Vec3 rotated;
    Vec3 offset;
    f32 total;
    f32 ratio;

    if (task->state_19 != 0 && task->state_19 != 5 && route_object_shown(object) == 0) {
        return;
    }
    config = object->resource_1C8->config_10;
    if (config->kind_00 >= 0xD) {
        record = field_record_find_first(2, config->argument_24);
        if (record == 0) {
            record = field_record_find_first(2, 0xFFFFFFFF);
        }
    } else {
        record = 0;
        config = 0;
    }
    switch (task->state_19) {
    case 0:
    case 0xFE:
        object_textures_register(object);
        task->state_19 = 1;
        break;
    case 1:
        if (record != 0 && record->state_08 == 0) {
            task->state_19 = 3;
            object->timer_180 = config->duration_34;
        }
        route_object_draw_plain_wrapped(object);
        break;
    case 2:
        if (record != 0 && record->state_08 == 1) {
            task->state_19 = 4;
            object->timer_180 = config->duration_34;
        }
        route_object_draw_plain_wrapped(object);
        break;
    case 3:
        object->timer_180--;
        if (object->timer_180 > 0) {
            total = (f32)config->duration_34;
            ratio = (total - (f32)object->timer_180) / total;
            offset.x = (f32)config->x_28 * ratio;
            offset.y = (f32)config->y_2C * ratio;
            offset.z = (f32)config->z_30 * ratio;
        } else {
            offset.x = (f32)config->x_28;
            offset.y = (f32)config->y_2C;
            offset.z = (f32)config->z_30;
            task->state_19 = 2;
        }
        place_object(object, &offset, &rotated);
        sync_attach(object);
        route_object_draw_plain_wrapped(object);
        break;
    case 4:
        object->timer_180--;
        if (object->timer_180 > 0) {
            ratio = (f32)config->duration_34;
            ratio = (f32)object->timer_180 / ratio;
            offset.x = (f32)config->x_28 * ratio;
            offset.y = (f32)config->y_2C * ratio;
            offset.z = (f32)config->z_30 * ratio;
            place_object(object, &offset, &rotated);
        } else {
            object->position_38.x = object->resource_1C8->base_44.x;
            object->position_38.y = object->resource_1C8->base_44.y;
            object->position_38.z = object->resource_1C8->base_44.z;
            task->state_19 = 1;
        }
        sync_attach(object);
        route_object_draw_plain_wrapped(object);
        break;
    default:
        route_task_release_models(task);
        break;
    }
}

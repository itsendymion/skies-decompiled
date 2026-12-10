typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Vec3s32 {
    s32 x;
    s32 y;
    s32 z;
} Vec3s32;

typedef struct Matrix4x4 {
    f32 m[4][4];
} Matrix4x4;

typedef struct Fn80110AA0Resource Fn80110AA0Resource;

struct Fn80110AA0Resource {
    u8 pad_00[0x08];
    u32 field_08;
    u8 pad_0C[0x04];
    u16 field_10;
    u16 field_12;
    u8 pad_14[0x04];
    Vec3f *position_18;
    u8 pad_1C[0x04];
    Vec3s32 *rotation_20;
};

typedef struct Fn80110AA0Link {
    u8 pad_00[0x04];
    u32 field_04;
} Fn80110AA0Link;

typedef struct Fn80110AA0State {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    u32 field_044;
    u32 field_048;
    u32 field_04C;
    u8 pad_050[0x178];
    Fn80110AA0Link *link_1C8;
} Fn80110AA0State;

typedef struct Fn80110AA0Input {
    u8 pad_00[0x18];
    Vec3f *position_18;
    u8 pad_1C[0x04];
    Vec3s32 *rotation_20;
} Fn80110AA0Input;

extern u8 lbl_802B30F0[];
extern const u8 ship_hull_points[];
extern const f32 lbl_80349D40;
extern const f32 lbl_80349D44;
extern const f32 lbl_80349D6C;
extern const f32 lbl_80349DB4;
extern Fn80110AA0Resource *selected_stop_volume;

extern Fn80110AA0Resource *collision_list_new_box(const void *input);
extern void collision_list_update_world(Fn80110AA0Resource *resource);
extern void collision_list_unlink(Fn80110AA0Resource *resource);
extern Fn80110AA0Resource *collision_list_touch_notify(Fn80110AA0Resource *source);
extern Fn80110AA0Resource *collision_list_notify_next(Fn80110AA0Resource *source,
                                       Fn80110AA0Resource *after);
extern void arena_free_list0(Fn80110AA0Resource *resource);

extern void render_matrix_set_identity(Matrix4x4 *matrix);
extern void render_matrix_translate(Matrix4x4 *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(Matrix4x4 *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(Matrix4x4 *matrix, Vec3f *input, Vec3f *output);
extern f32 vector_normalise(Vec3f *vector);
extern f32 vector_dot_product(Vec3f *first, Vec3f *second);
extern double fn_80262990(double value);

Fn80110AA0Resource *ship_stop_find_ahead(Fn80110AA0State *state,
                                Fn80110AA0Input *input,
                                s32 angle,
                                s32 mode) {
    Vec3f output;
    Vec3f position;
    Matrix4x4 matrix;
    Fn80110AA0Resource *resource;
    Fn80110AA0Resource *selected;
    Fn80110AA0Resource *node;
    Fn80110AA0State *owner = state;
    Fn80110AA0Input *transform = input;
    s32 rotation = angle;
    s32 kind = mode;

    position = *(const Vec3f *)lbl_802B30F0;
    resource = collision_list_new_box(ship_hull_points);
    resource->field_10 = 0x8000;
    resource->field_12 = 0x2F;
    resource->field_08 = owner->link_1C8->field_04;

    render_matrix_set_identity(&matrix);
    render_matrix_translate(&matrix, transform->position_18->x,
                transform->position_18->y, transform->position_18->z);
    render_matrix_rotate_zyx(&matrix, transform->rotation_20->x, rotation,
                transform->rotation_20->z);
    render_matrix_translate(&matrix, lbl_80349D44, lbl_80349D44, lbl_80349DB4);
    render_matrix_transform_point(&matrix, &position, &output);

    resource->position_18->x = output.x;
    resource->position_18->y = output.y;
    resource->position_18->z = output.z;
    resource->rotation_20->x = transform->rotation_20->x;
    resource->rotation_20->y = transform->rotation_20->y;
    resource->rotation_20->z = transform->rotation_20->z;
    collision_list_update_world(resource);

    selected = 0;
    node = collision_list_touch_notify(resource);
    if (node != 0) {
        do {
            if (node->field_12 == 0x28 || node->field_12 == 0x14 ||
                node->field_12 == 0x1D) {
                selected = node;
                break;
            }
            node = collision_list_notify_next(resource, node);
        } while (node != 0);
    }

    if (selected != 0 && kind == 1 && selected_stop_volume->field_12 != 0x1D) {
        render_matrix_set_identity(&matrix);
        render_matrix_rotate_zyx(&matrix, owner->field_044, owner->field_048,
                    owner->field_04C);
        position.z = lbl_80349D40;
        render_matrix_transform_point(&matrix, &position, &output);
        position.x = selected->position_18->x - owner->field_038;
        position.y = selected->position_18->y - owner->field_03C;
        position.z = selected->position_18->z - owner->field_040;
        vector_normalise(&position);
        if ((s32)(u16)(lbl_80349D6C *
                       (f32)fn_80262990(vector_dot_product(&output, &position))) >
            0x2000) {
            selected = 0;
        }
    }

    collision_list_unlink(resource);
    arena_free_list0(resource);
    return selected;
}

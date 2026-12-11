typedef unsigned char u8;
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

typedef struct CollisionListUpdateWorldResource CollisionListUpdateWorldResource;

typedef struct CollisionListUpdateWorldResourceEntry {
    s32 type;
} CollisionListUpdateWorldResourceEntry;

struct CollisionListUpdateWorldResource {
    u8 pad_00[0x0C];
    s16 count_0C;
    u8 pad_0E[0x0A];
    Vec3f *position_18;
    Vec3f *scale_1C;
    Vec3s32 *rotation_20;
    Vec3f *position2_24;
    Vec3s32 *rotation2_28;
    u8 pad_2C[0x08];
    CollisionListUpdateWorldResourceEntry entries_34[1];
};

extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void *collision_shape_to_world(void *matrix, Vec3f *scale,
                         CollisionListUpdateWorldResourceEntry *entry);

void collision_list_update_world(CollisionListUpdateWorldResource *resource)
{
    u8 matrix[0x40];
    CollisionListUpdateWorldResourceEntry *entry;
    s32 index;

    render_matrix_set_identity(matrix);
    if (resource->position_18 != 0) {
        render_matrix_translate(matrix, resource->position_18->x,
                    resource->position_18->y, resource->position_18->z);
    }
    if (resource->rotation_20 != 0) {
        render_matrix_rotate_yxz(matrix, resource->rotation_20->x,
                    resource->rotation_20->y, resource->rotation_20->z);
    }
    if (resource->position2_24 != 0) {
        render_matrix_translate(matrix, resource->position2_24->x,
                    resource->position2_24->y, resource->position2_24->z);
    }
    if (resource->rotation2_28 != 0) {
        render_matrix_rotate_yxz(matrix, resource->rotation2_28->x,
                    resource->rotation2_28->y, resource->rotation2_28->z);
    }

    entry = resource->entries_34;
    index = 0;
    while (index < resource->count_0C) {
        entry = collision_shape_to_world(matrix, resource->scale_1C, entry);
        index++;
    }
}

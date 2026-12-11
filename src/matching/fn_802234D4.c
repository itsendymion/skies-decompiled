typedef float f32;
typedef signed short s16;
typedef signed int s32;

typedef struct PoolResourceMovedVec3f {
    f32 x;
    f32 y;
    f32 z;
} PoolResourceMovedVec3f;

typedef struct PoolResourceMovedVec3i {
    s32 x;
    s32 y;
    s32 z;
} PoolResourceMovedVec3i;

typedef struct PoolResourceMovedLink {
    void *value_00;
    s16 kind_04;
} PoolResourceMovedLink;

typedef struct PoolResourceMovedObject {
    unsigned char pad_00[6];
    unsigned short flags_06;
    PoolResourceMovedLink *link_08;
    unsigned char pad_0C[0x10];
    PoolResourceMovedVec3f *position_1C;
    PoolResourceMovedVec3f *scale_20;
    PoolResourceMovedVec3i *rotation_24;
    PoolResourceMovedVec3f *position2_28;
    PoolResourceMovedVec3i *rotation2_2C;
    unsigned char pad_30[0x24];
    PoolResourceMovedVec3f cached_position_54;
    PoolResourceMovedVec3i cached_rotation_60;
} PoolResourceMovedObject;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern void model_probe_store_matrices(void *value);
extern void render_matrix_pop(void);
extern void pool_resource_snapshot_pose(PoolResourceMovedObject *object);

void pool_resource_moved(PoolResourceMovedObject *object)
{
    PoolResourceMovedLink *link;

    if (object->flags_06 == 0) {
        return;
    }

    link = object->link_08;
    if (link != 0 && (object->flags_06 & 4) != 0 && link->kind_04 == 2) {
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_set_identity(0);
        render_matrix_translate(0, object->position_1C->x, object->position_1C->y,
                    object->position_1C->z);
        render_matrix_rotate_yxz(0, object->rotation_24->x, object->rotation_24->y,
                    object->rotation_24->z);
        render_matrix_scale(0, object->scale_20->x, object->scale_20->y,
                    object->scale_20->z);
        render_matrix_translate(0, object->position2_28->x, object->position2_28->y,
                    object->position2_28->z);
        render_matrix_rotate_yxz(0, object->rotation2_2C->x, object->rotation2_2C->y,
                    object->rotation2_2C->z);
        model_probe_store_matrices(link->value_00);
        render_matrix_pop();
    }

    if ((object->flags_06 & 1) != 0) {
        pool_resource_snapshot_pose(object);
    }

    if ((object->flags_06 & 2) != 0) {
        {
            PoolResourceMovedVec3f *source = object->position2_28;

            object->cached_position_54.x = source->x;
            object->cached_position_54.y = source->y;
            object->cached_position_54.z = source->z;
        }
        {
            PoolResourceMovedVec3i *source = object->rotation2_2C;

            object->cached_rotation_60.x = source->x;
            object->cached_rotation_60.y = source->y;
            object->cached_rotation_60.z = source->z;
        }
    }
    object->flags_06 = 0;
}

typedef float f32;
typedef signed short s16;
typedef signed int s32;

typedef struct PoolResourceSetMatricesVec3f {
    f32 x;
    f32 y;
    f32 z;
} PoolResourceSetMatricesVec3f;

typedef struct PoolResourceSetMatricesVec3i {
    s32 x;
    s32 y;
    s32 z;
} PoolResourceSetMatricesVec3i;

typedef struct PoolResourceSetMatricesLink {
    void *value_00;
    s16 kind_04;
} PoolResourceSetMatricesLink;

typedef struct PoolResourceSetMatricesObject {
    unsigned char pad_00[8];
    PoolResourceSetMatricesLink *link_08;
    unsigned char pad_0C[0x10];
    PoolResourceSetMatricesVec3f *position_1C;
    PoolResourceSetMatricesVec3f *scale_20;
    PoolResourceSetMatricesVec3i *rotation_24;
    PoolResourceSetMatricesVec3f *position2_28;
    PoolResourceSetMatricesVec3i *rotation2_2C;
} PoolResourceSetMatricesObject;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern void model_probe_store_matrices(void *value);
extern void render_matrix_pop(void);
extern void resource_cache_transforms(PoolResourceSetMatricesObject *object);

void pool_resource_set_matrices(PoolResourceSetMatricesObject *object)
{
    PoolResourceSetMatricesLink *link = object->link_08;

    if (link != 0 && link->kind_04 == 2) {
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
    resource_cache_transforms(object);
}

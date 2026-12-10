typedef float f32;
typedef signed short s16;
typedef signed int s32;

typedef struct Vec3f802234D4 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f802234D4;

typedef struct Vec3i802234D4 {
    s32 x;
    s32 y;
    s32 z;
} Vec3i802234D4;

typedef struct Link802234D4 {
    void *value_00;
    s16 kind_04;
} Link802234D4;

typedef struct Object802234D4 {
    unsigned char pad_00[6];
    unsigned short flags_06;
    Link802234D4 *link_08;
    unsigned char pad_0C[0x10];
    Vec3f802234D4 *position_1C;
    Vec3f802234D4 *scale_20;
    Vec3i802234D4 *rotation_24;
    Vec3f802234D4 *position2_28;
    Vec3i802234D4 *rotation2_2C;
    unsigned char pad_30[0x24];
    Vec3f802234D4 cached_position_54;
    Vec3i802234D4 cached_rotation_60;
} Object802234D4;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern void model_probe_store_matrices(void *value);
extern void render_matrix_pop(void);
extern void pool_resource_snapshot_pose(Object802234D4 *object);

void pool_resource_moved(Object802234D4 *object)
{
    Link802234D4 *link;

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
            Vec3f802234D4 *source = object->position2_28;

            object->cached_position_54.x = source->x;
            object->cached_position_54.y = source->y;
            object->cached_position_54.z = source->z;
        }
        {
            Vec3i802234D4 *source = object->rotation2_2C;

            object->cached_rotation_60.x = source->x;
            object->cached_rotation_60.y = source->y;
            object->cached_rotation_60.z = source->z;
        }
    }
    object->flags_06 = 0;
}

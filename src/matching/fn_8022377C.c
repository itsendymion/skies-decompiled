typedef unsigned char u8;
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

typedef struct Link {
    void *value_00;
    s16 kind_04;
} Link;

typedef struct TransformResource {
    u8 pad_00[6];
    u16 flags_06;
    Link *link_08;
    u8 pad_0C[0x10];
    Vec3f *position_1C;
    Vec3f *scale_20;
    Vec3s32 *rotation_24;
    Vec3f *position2_28;
    Vec3s32 *rotation2_2C;
    u8 pad_30[2];
    s16 selector_32;
} TransformResource;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern s32 model_probe_map_point(Vec3f *output, Vec3f *input,
                       void *node, s16 *selector);
extern void render_matrix_pop(void);
extern void resource_carry_point_two(Vec3f *destination, Vec3f *source,
                        TransformResource *resource);

s32 resource_carry_point(Vec3f *destination, Vec3f *source,
                TransformResource *resource, TransformResource *value)
{
    Link *link;
    s16 selector[26];
    s32 result = 0;

    if (destination != source) {
        destination->x = source->x;
        destination->y = source->y;
        destination->z = source->z;
    }

    if (resource->flags_06 != 0) {
        link = resource->link_08;
        if (link != 0) {
            if ((resource->flags_06 & 4) != 0 && link->kind_04 == 2) {
                selector[25] = value->selector_32;

                render_matrix_push();
                light_bank1_to_view_space();
                light_bank2_to_view_space();
                render_matrix_set_identity(0);
                render_matrix_translate(0, resource->position_1C->x,
                            resource->position_1C->y, resource->position_1C->z);
                render_matrix_rotate_yxz(0, resource->rotation_24->x,
                            resource->rotation_24->y, resource->rotation_24->z);
                render_matrix_scale(0, resource->scale_20->x,
                            resource->scale_20->y, resource->scale_20->z);
                render_matrix_translate(0, resource->position2_28->x,
                            resource->position2_28->y, resource->position2_28->z);
                render_matrix_rotate_yxz(0, resource->rotation2_2C->x,
                            resource->rotation2_2C->y, resource->rotation2_2C->z);
                model_probe_map_point(destination, source, link->value_00, selector);
                render_matrix_pop();
                result = 1;
            } else if ((resource->flags_06 & 3) != 0) {
                resource_carry_point_two(destination, source, resource);
                result = 1;
            }
        }
    }

    return result;
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct GroundTestPositionVec3f {
    f32 x;
    f32 y;
    f32 z;
} GroundTestPositionVec3f;

typedef struct GroundTestPositionVec3i {
    s32 x;
    s32 y;
    s32 z;
} GroundTestPositionVec3i;

typedef struct GroundTestPositionLink {
    void *value_00;
    s16 kind_04;
} GroundTestPositionLink;

typedef struct GroundTestPositionResource {
    u8 pad_00[8];
    GroundTestPositionLink *link_08;
    u8 pad_0C[0x10];
    GroundTestPositionVec3f *position_1C;
    GroundTestPositionVec3f *scale_20;
    GroundTestPositionVec3i *rotation_24;
    GroundTestPositionVec3f *position2_28;
    GroundTestPositionVec3i *rotation2_2C;
} GroundTestPositionResource;

typedef struct GroundTestPositionState {
    u8 pad_00[0x24];
    u16 selector_24;
    u8 pad_26[0x0A];
    u16 flags_30;
} GroundTestPositionState;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern s32 ground_grid_triangle_at_or_below(void *arg0, void *value, void *state);
extern s32 ground_grid_nearest_triangle(void *arg0, void *value, void *state);
extern s32 ground_grid_triangle_under(void *arg0, void *value, void *state);
extern s32 model_probe_triangle_under(void *arg0, void *value, void *state);
extern s32 model_probe_triangle_at_or_below(void *arg0, void *value, void *state);
extern void render_matrix_pop(void);
extern u16 ground_attribute_code_from_decimal(u16 value);

s32 ground_test_position(GroundTestPositionResource *resource, void *arg1,
                GroundTestPositionState *state)
{
    GroundTestPositionLink *link;
    s32 result;

    link = resource->link_08;
    if (link == 0) {
        return 0;
    }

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

    switch (link->kind_04) {
    case 1:
        if ((state->flags_30 & 1) != 0) {
            result = ground_grid_triangle_at_or_below(arg1, link->value_00, state);
        } else if ((state->flags_30 & 4) != 0) {
            result = ground_grid_nearest_triangle(arg1, link->value_00, state);
        } else {
            result = ground_grid_triangle_under(arg1, link->value_00, state);
        }
        break;
    case 2:
        if ((state->flags_30 & 1) == 0) {
            result = model_probe_triangle_under(arg1, link->value_00, state);
        } else {
            result = model_probe_triangle_at_or_below(arg1, link->value_00, state);
        }
        break;
    default:
        result = 0;
        break;
    }

    render_matrix_pop();
    if (result != 0) {
        state->selector_24 = ground_attribute_code_from_decimal(state->selector_24);
    }
    return result;
}

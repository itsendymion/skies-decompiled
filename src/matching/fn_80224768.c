typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct GroundProbeNodeTreeVec3f {
    f32 x;
    f32 y;
    f32 z;
} GroundProbeNodeTreeVec3f;

typedef struct GroundProbeNodeTreeVec3i {
    s32 x;
    s32 y;
    s32 z;
} GroundProbeNodeTreeVec3i;

typedef struct GroundProbeNodeTreeLink {
    void *value_00;
    s16 kind_04;
} GroundProbeNodeTreeLink;

typedef struct GroundProbeNodeTreeResource {
    u8 pad_00[8];
    GroundProbeNodeTreeLink *link_08;
    u8 pad_0C[0x10];
    GroundProbeNodeTreeVec3f *position_1C;
    GroundProbeNodeTreeVec3f *scale_20;
    GroundProbeNodeTreeVec3i *rotation_24;
    GroundProbeNodeTreeVec3f *position2_28;
    GroundProbeNodeTreeVec3i *rotation2_2C;
} GroundProbeNodeTreeResource;

typedef struct GroundProbeNodeTreeState {
    u8 pad_00[0x24];
    u16 selector_24;
} GroundProbeNodeTreeState;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern s32 model_probe_segment(void *arg0, void *arg1, void *arg2, void *arg3);
extern void render_matrix_pop(void);
extern u16 ground_attribute_code_from_decimal(u16 value);

s32 ground_probe_node_tree(void *arg0, GroundProbeNodeTreeState *state, void *arg2,
                GroundProbeNodeTreeResource *resource)
{
    GroundProbeNodeTreeLink *link;
    s32 result;

    link = resource->link_08;
    if (link == 0) {
        return 0;
    }

    if (link->kind_04 == 2) {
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
        result = model_probe_segment(arg0, arg2, link->value_00, state);
        render_matrix_pop();
        if (result != 0) {
            state->selector_24 = ground_attribute_code_from_decimal(state->selector_24);
        }
    } else {
        result = 0;
    }

    return result;
}

typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct ModelProbeTriangleUnderVec3 {
    f32 x;
    f32 y;
    f32 z;
} ModelProbeTriangleUnderVec3;

typedef struct ModelProbeTriangleUnderVec2 {
    f32 x;
    f32 y;
} ModelProbeTriangleUnderVec2;

typedef struct ModelProbeTriangleUnderCorner {
    u16 index;
    s16 flag;
} ModelProbeTriangleUnderCorner;

typedef struct ModelProbeTriangleUnderMesh {
    f32 x_00;
    f32 y_04;
    f32 z_08;
    f32 radius_0C;
    f32 *vertices_10;
    s32 strip_count_14;
    u8 pad_18[0x40];
    u16 strips_58[1];
} ModelProbeTriangleUnderMesh;

typedef struct ModelProbeTriangleUnderHit {
    ModelProbeTriangleUnderVec3 first_00;
    ModelProbeTriangleUnderVec3 second_0C;
    ModelProbeTriangleUnderVec3 third_18;
    u16 flag_24;
    u8 pad_26[0xC];
    s16 selector_32;
} ModelProbeTriangleUnderHit;

typedef struct ModelProbeTriangleUnderNode ModelProbeTriangleUnderNode;

struct ModelProbeTriangleUnderNode {
    ModelProbeTriangleUnderMesh *mesh_00;
    s16 field_04;
    s16 selector_06;
    ModelProbeTriangleUnderVec3 position_08;
    s32 rotation_14[3];
    ModelProbeTriangleUnderVec3 scale_20;
    ModelProbeTriangleUnderNode *child_2C;
    ModelProbeTriangleUnderNode *next_30;
};

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_current_translate(ModelProbeTriangleUnderVec3 *position);
extern void render_matrix_current_rotate_euler(s32 *rotation, s32 repeat_z);
extern void render_matrix_current_scale(ModelProbeTriangleUnderVec3 *scale);
extern s32 render_matrix_invert(void *matrix);
extern void render_matrix_transform_point(s32 matrix, ModelProbeTriangleUnderVec3 *input, ModelProbeTriangleUnderVec3 *output);
extern void render_matrix_pop(void);
extern s32 triangle_contains_xz(ModelProbeTriangleUnderVec2 *point, ModelProbeTriangleUnderVec3 *first, ModelProbeTriangleUnderVec3 *second, ModelProbeTriangleUnderVec3 *third);

s32 model_probe_triangle_under(ModelProbeTriangleUnderVec3 *input, ModelProbeTriangleUnderNode *node, ModelProbeTriangleUnderHit *hit)
{
    ModelProbeTriangleUnderVec3 transformed;
    ModelProbeTriangleUnderVec2 point;
    s32 strips;
    u16 *p;
    ModelProbeTriangleUnderMesh *mesh;
    f32 *vertices;
    s32 triangles;
    ModelProbeTriangleUnderVec3 *first;
    ModelProbeTriangleUnderVec3 *second;
    ModelProbeTriangleUnderVec3 *third;
    s32 found;
    s32 a;
    s32 b;
    s32 c;
    s32 flag;

    found = 0;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_current_translate(&node->position_08);
    render_matrix_current_rotate_euler(node->rotation_14, 0);
    render_matrix_current_scale(&node->scale_20);

    mesh = node->mesh_00;
    if (mesh != 0) {
        if ((strips = mesh->strip_count_14) > 0) {
            render_matrix_push();
            light_bank1_to_view_space();
            light_bank2_to_view_space();
            render_matrix_invert(0);
            render_matrix_transform_point(0, input, &transformed);
            render_matrix_pop();
            point.x = transformed.x - mesh->x_00;
            point.y = transformed.z - mesh->z_08;
            if (mesh->radius_0C >= point.x * point.x + point.y * point.y) {
                point.x = transformed.x;
                point.y = transformed.z;
                p = mesh->strips_58;
                vertices = mesh->vertices_10;
                do {
                    triangles = p[0] - 2;
                    p += 2;
                    do {
                        a = p[0];
                        b = p[2];
                        c = p[4];
                        flag = *(s16 *)(p + 5);
                        second = (ModelProbeTriangleUnderVec3 *)&vertices[b];
                        if (flag < 0) {
                            first = (ModelProbeTriangleUnderVec3 *)&vertices[c];
                            third = (ModelProbeTriangleUnderVec3 *)&vertices[a];
                        } else {
                            first = (ModelProbeTriangleUnderVec3 *)&vertices[a];
                            third = (ModelProbeTriangleUnderVec3 *)&vertices[c];
                        }
                        found = triangle_contains_xz(&point, first, second, third);
                        if (found != 0) {
                            if (hit != 0) {
                                render_matrix_transform_point(0, first, &hit->first_00);
                                render_matrix_transform_point(0, second, &hit->second_0C);
                                render_matrix_transform_point(0, third, &hit->third_18);
                                hit->selector_32 = node->selector_06;
                                hit->flag_24 = *(s16 *)(p + 5) & 0x7FFF;
                            }
                            break;
                        }
                        p += 2;
                    } while (--triangles > 0);
                    p += 4;
                } while (--strips > 0 && found == 0);
            }
        }
    }

    if (node->child_2C != 0 && found == 0) {
        found = model_probe_triangle_under(input, node->child_2C, hit);
    }
    render_matrix_pop();
    if (node->next_30 != 0 && found == 0) {
        found = model_probe_triangle_under(input, node->next_30, hit);
    }
    return found;
}

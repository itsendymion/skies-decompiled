typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct Fn801D30DCVec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn801D30DCVec3;

typedef struct Fn801D30DCVec2 {
    f32 x;
    f32 y;
} Fn801D30DCVec2;

typedef struct Fn801D30DCCorner {
    u16 index;
    s16 flag;
} Fn801D30DCCorner;

typedef struct Fn801D30DCMesh {
    f32 x_00;
    f32 y_04;
    f32 z_08;
    f32 radius_0C;
    f32 *vertices_10;
    s32 strip_count_14;
    u8 pad_18[0x40];
    u16 strips_58[1];
} Fn801D30DCMesh;

typedef struct Fn801D30DCHit {
    Fn801D30DCVec3 first_00;
    Fn801D30DCVec3 second_0C;
    Fn801D30DCVec3 third_18;
    u16 flag_24;
    u8 pad_26[0xC];
    s16 selector_32;
} Fn801D30DCHit;

typedef struct Fn801D30DCNode Fn801D30DCNode;

struct Fn801D30DCNode {
    Fn801D30DCMesh *mesh_00;
    s16 field_04;
    s16 selector_06;
    Fn801D30DCVec3 position_08;
    s32 rotation_14[3];
    Fn801D30DCVec3 scale_20;
    Fn801D30DCNode *child_2C;
    Fn801D30DCNode *next_30;
};

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_current_translate(Fn801D30DCVec3 *position);
extern void render_matrix_current_rotate_euler(s32 *rotation, s32 repeat_z);
extern void render_matrix_current_scale(Fn801D30DCVec3 *scale);
extern s32 render_matrix_invert(void *matrix);
extern void render_matrix_transform_point(s32 matrix, Fn801D30DCVec3 *input, Fn801D30DCVec3 *output);
extern void render_matrix_pop(void);
extern s32 triangle_contains_xz(Fn801D30DCVec2 *point, Fn801D30DCVec3 *first, Fn801D30DCVec3 *second, Fn801D30DCVec3 *third);

extern const f32 lbl_8034BDB8;
extern void geometry_three_point_normal(Fn801D30DCVec3 *first, Fn801D30DCVec3 *second, Fn801D30DCVec3 *third, Fn801D30DCVec3 *normal);

s32 model_probe_triangle_at_or_below(Fn801D30DCVec3 *input, Fn801D30DCNode *node, Fn801D30DCHit *hit)
{
    Fn801D30DCVec3 transformed;
    Fn801D30DCVec3 normal;
    Fn801D30DCVec2 point;
    Fn801D30DCMesh *mesh;
    s32 strips;
    s32 triangles;
    u16 *p;
    Fn801D30DCVec3 *first;
    Fn801D30DCVec3 *second;
    Fn801D30DCVec3 *third;
    f32 *vertices;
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
                        second = (Fn801D30DCVec3 *)&vertices[b];
                        if (flag < 0) {
                            first = (Fn801D30DCVec3 *)&vertices[c];
                            third = (Fn801D30DCVec3 *)&vertices[a];
                        } else {
                            first = (Fn801D30DCVec3 *)&vertices[a];
                            third = (Fn801D30DCVec3 *)&vertices[c];
                        }
                        found = triangle_contains_xz(&point, first, second, third);
                        if (found != 0) {
                            geometry_three_point_normal(first, second, third, &normal);
                            if (lbl_8034BDB8 > normal.x * (point.x - first->x) + normal.y * (transformed.y - first->y) + normal.z * (point.y - first->z)) {
                                found = 0;
                            } else {
                                break;
                            }
                        }
                        p += 2;
                    } while (--triangles > 0 && found == 0);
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
                    p += 4;
                } while (--strips > 0 && found == 0);
            }
        }
    }

    if (node->child_2C != 0 && found == 0) {
        found = model_probe_triangle_at_or_below(input, node->child_2C, hit);
    }
    render_matrix_pop();
    if (node->next_30 != 0 && found == 0) {
        found = model_probe_triangle_at_or_below(input, node->next_30, hit);
    }
    return found;
}

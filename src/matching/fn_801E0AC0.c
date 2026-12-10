typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn801E0AC0Vec {
    f32 x;
    f32 y;
    f32 z;
} Fn801E0AC0Vec;

typedef struct Fn801E0AC0Plane {
    Fn801E0AC0Vec point;
    Fn801E0AC0Vec normal;
} Fn801E0AC0Plane;

typedef struct Fn801E0AC0Result {
    f32 distance;
    Fn801E0AC0Vec position;
    Fn801E0AC0Vec direction;
} Fn801E0AC0Result;

typedef struct Fn801E0AC0Bounds {
    Fn801E0AC0Vec min;
    Fn801E0AC0Vec max;
    f32 scale;
} Fn801E0AC0Bounds;

typedef struct Fn801E0AC0Node {
    u32 flags;
    void **data;
    Fn801E0AC0Vec translation;
    s32 rotation_x;
    s32 rotation_y;
    s32 rotation_z;
    Fn801E0AC0Vec scale;
    struct Fn801E0AC0Node *child;
    struct Fn801E0AC0Node *sibling;
} Fn801E0AC0Node;

typedef struct Fn801E0AC0Output {
    u8 *commands;
    Fn801E0AC0Result *results;
    s32 count;
} Fn801E0AC0Output;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_pop(void);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(s32 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_copy_current_out(f32 matrix[4][4]);
extern s32 render_matrix_invert(f32 matrix[4][4]);
extern u8 *ninja_find_first_vertex_chunk(void *encoded);
extern s32 ninja_vertex_stride_words(s32 type);
extern void vertex_set_move_toward_plane(Fn801E0AC0Result *result, Fn801E0AC0Plane *plane, void *matrix, Fn801E0AC0Bounds *bounds);

Fn801E0AC0Output *vertex_set_projection_walk(Fn801E0AC0Plane *plane, Fn801E0AC0Node *node, Fn801E0AC0Output *output,
                                 Fn801E0AC0Bounds *bounds)
{
    s32 length;
    f32 matrix[4][4];
    Fn801E0AC0Plane local;
    u8 *command;
    s32 count;
    Fn801E0AC0Result *result;
    u8 *payload;
    s32 type;
    s32 stride;

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    if (!(node->flags & 1)) {
        render_matrix_translate(0, node->translation.x, node->translation.y, node->translation.z);
    }
    if (!(node->flags & 2)) {
        render_matrix_rotate_zyx(0, node->rotation_x, node->rotation_y, node->rotation_z);
    }
    if (!(node->flags & 4)) {
        render_matrix_scale(0, node->scale.x, node->scale.y, node->scale.z);
    }
    if (!(node->flags & 8) && node->data != 0) {
        command = ninja_find_first_vertex_chunk(*node->data);
        if (output->commands == command) {
            render_matrix_copy_current_out(matrix);
            render_matrix_invert(matrix);
            local.point.x = plane->point.x;
            local.point.y = plane->point.y;
            local.point.z = plane->point.z;
            local.normal.x = plane->normal.x;
            local.normal.y = plane->normal.y;
            local.normal.z = plane->normal.z;
            result = output->results;
            output->count = 0;
            do {
                /* Command header: u16 length (words), u16 type (low byte used). */
                type = (u8)*(u16 *)(command + 2);
                payload = command + 4;
                length = *(u16 *)command;
                stride = ninja_vertex_stride_words(type);
                if (stride >= 0) {
                    count = *(u16 *)payload;
                }
                if (!(0 <= stride)) {
                    length = stride & 0xFFFF;
                }
                if (stride > 0) {
                    output->count += count;
                    do {
                        vertex_set_move_toward_plane(result, &local, matrix, bounds);
                        count--;
                        result++;
                    } while (count > 0);
                }
                command = payload + length * 4;
            } while (type != 0xFF);
            output++;
        }
    }
    if (node->child != 0 && !(node->flags & 0x10)) {
        output = vertex_set_projection_walk(plane, node->child, output, bounds);
    }
    render_matrix_pop();
    if (node->sibling != 0) {
        output = vertex_set_projection_walk(plane, node->sibling, output, bounds);
    }
    return output;
}

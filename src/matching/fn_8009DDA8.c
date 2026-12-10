typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Resource {
    u32 *descriptor;
} Resource;

extern float lbl_80348D70;

extern void render_matrix_set_identity(void *matrix);
extern void matrix_stack_pop(void *matrix);
extern void *model_chunk_vertex_data_offset(int token, u8 *base);
extern void render_matrix_transform_point(void *matrix, Vec3 *input, Vec3 *output);
extern float vector_length(Vec3 *vector);

float chunk_model_extent(s32 axes, void *matrix, Resource *resource, Vec3 *scale)
{
    Vec3 input, output;
    u32 *descriptor;
    u32 format;
    s16 count;
    float *cursor;
    s32 i;
    float best, length;

    render_matrix_set_identity(matrix);
    descriptor = resource->descriptor;
    best = lbl_80348D70;
    if (descriptor == 0) {
        return best;
    }
    format = *descriptor++;
    count = (s16)(*descriptor++ >> 16);
    cursor = (float *)descriptor;
    for (i = 0; i < count; i++) {
        if (axes & 1) {
            input.x = cursor[0] * scale->x;
        } else {
            input.x = lbl_80348D70;
        }
        if (axes & 2) {
            input.y = cursor[1] * scale->y;
        } else {
            input.y = lbl_80348D70;
        }
        if (axes & 4) {
            input.z = cursor[2] * scale->z;
        } else {
            input.z = lbl_80348D70;
        }
        cursor = model_chunk_vertex_data_offset(format, (u8 *)cursor);
        render_matrix_transform_point(matrix, &input, &output);
        length = vector_length(&output);
        if (length > best) {
            best = length;
        }
    }
    matrix_stack_pop(matrix);
    return best;
}

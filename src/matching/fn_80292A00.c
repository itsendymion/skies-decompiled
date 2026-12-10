typedef signed int s32;
typedef float f32;
typedef unsigned char u8;

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

extern void *matrix_stack_top;
extern s32 loaded_position_matrix;

extern void fn_80239010(void *dst, void *src);
extern void fn_80238B60(void *dst, void *src, void *fallback);

void render_matrix_current_rotate_axis_angle(f32 *src, f32 angle) {
    Vec4 params;
    u8 scratch[0x30];
    Vec4 *params_ptr;
    void *scratch_ptr;
    void *dst;

    params_ptr = &params;
    scratch_ptr = scratch;

    params_ptr->x = src[0];
    params_ptr->y = src[1];
    params_ptr->z = src[2];
    params_ptr->w = angle;

    fn_80239010(scratch_ptr, params_ptr);
    dst = matrix_stack_top;
    fn_80238B60(dst, scratch, dst);
    loaded_position_matrix = 5;
}

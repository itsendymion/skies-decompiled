typedef signed int s32;
typedef float f32;
typedef unsigned char u8;

extern void *matrix_stack_top;
extern s32 loaded_position_matrix;
extern void fn_80238D74(void *out, s32 axis, f32 angle);
extern void fn_80238B60(void *dst, void *src, void *fallback);

void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z)
{
    u8 scratch[0x30];
    void *dst;

    if (matrix != 0) {
        dst = matrix;
    } else {
        loaded_position_matrix = 5;
        dst = matrix_stack_top;
    }

    if (y != 0) {
        fn_80238D74(scratch, 0x59, (f32)y * (3.141592f / 32768.0f));
        fn_80238B60(dst, scratch, dst);
    }
    if (x != 0) {
        fn_80238D74(scratch, 0x58, (f32)x * (3.141592f / 32768.0f));
        fn_80238B60(dst, scratch, dst);
    }
    if (z != 0) {
        fn_80238D74(scratch, 0x5A, (f32)z * (3.141592f / 32768.0f));
        fn_80238B60(dst, scratch, dst);
    }
}

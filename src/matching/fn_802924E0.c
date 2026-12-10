typedef signed int s32;
typedef float f32;
typedef unsigned char u8;

extern void *matrix_stack_top;
extern s32 loaded_position_matrix;
extern void fn_80238FB4(void *out, f32 x, f32 y, f32 z);
extern void fn_80238B60(void *dst, void *src, void *fallback);

void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z)
{
    u8 scratch[0x30];
    void *dst;

    if (matrix != 0) {
        dst = matrix;
    } else {
        loaded_position_matrix = 5;
        dst = matrix_stack_top;
    }
    fn_80238FB4(scratch, x, y, z);
    fn_80238B60(dst, scratch, dst);
}

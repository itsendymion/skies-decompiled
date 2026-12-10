typedef signed int s32;
typedef float f32;
typedef unsigned char u8;

extern void *matrix_stack_top;
extern s32 loaded_position_matrix;
extern void fn_80238FB4(void *out, f32 x, f32 y, f32 z);
extern void fn_80238B60(void *dst, void *src, void *fallback);

/* Post-multiplies `matrix` (or the current matrix-stack entry when null) by
   a translation matrix built from `translation` (fn_80238FB4 is PSMTXTrans). */
void render_matrix_translate_by_vector(void *matrix, f32 *translation)
{
    u8 scratch[0x30];
    void *dst;

    if (matrix != 0) {
        dst = matrix;
    } else {
        loaded_position_matrix = 5;
        dst = matrix_stack_top;
    }
    fn_80238FB4(scratch, translation[0], translation[1], translation[2]);
    fn_80238B60(dst, scratch, dst);
}

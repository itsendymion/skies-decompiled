typedef signed int s32;
typedef unsigned char u8;

extern void *matrix_stack_top;
extern s32 loaded_position_matrix;

extern void fn_80239010(void *dst, void *src);
extern void fn_80238B60(void *dst, void *src, void *fallback);

void render_matrix_current_rotate_quaternion(void *src) {
    u8 scratch[0x30];
    void *dst;

    fn_80239010(scratch, src);
    dst = matrix_stack_top;
    fn_80238B60(dst, scratch, dst);
    loaded_position_matrix = 5;
}

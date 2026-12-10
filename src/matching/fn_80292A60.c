typedef signed int s32;
typedef float f32;
typedef unsigned char u8;

extern void *matrix_stack_top;
extern s32 loaded_position_matrix;

extern void fn_80238D74(void *out, s32 axis, f32 angle);
extern void fn_80238FE8(void *out, f32 x, f32 y, f32 z);
extern void fn_80238FB4(void *out, f32 x, f32 y, f32 z);
extern void fn_80238B60(void *dst, void *src, void *fallback);

void render_matrix_current_rotate_euler(s32 *angles, s32 repeat_z) {
    u8 scratch[0x30];
    f32 x;
    f32 y;
    f32 z;
    void *dst;

    loaded_position_matrix = 5;
    x = (f32)angles[0];
    y = (f32)angles[1];
    z = (f32)angles[2];

    if (repeat_z == 0 && z != 0.0f) {
        fn_80238D74(scratch, 0x5A, z * (3.141592f / 32768.0f));
        dst = matrix_stack_top;
        fn_80238B60(dst, scratch, dst);
    }

    if (y != 0.0f) {
        fn_80238D74(scratch, 0x59, y * (3.141592f / 32768.0f));
        dst = matrix_stack_top;
        fn_80238B60(dst, scratch, dst);
    }

    if (x != 0.0f) {
        fn_80238D74(scratch, 0x58, x * (3.141592f / 32768.0f));
        dst = matrix_stack_top;
        fn_80238B60(dst, scratch, dst);
    }

    if (repeat_z != 0 && z != 0.0f) {
        fn_80238D74(scratch, 0x5A, z * (3.141592f / 32768.0f));
        dst = matrix_stack_top;
        fn_80238B60(dst, scratch, dst);
    }
}

void render_matrix_current_scale(f32 *src) {
    u8 scratch[0x30];
    void *dst;

    fn_80238FE8(scratch, src[0], src[1], src[2]);
    dst = matrix_stack_top;
    fn_80238B60(dst, scratch, dst);
    loaded_position_matrix = 5;
}

void render_matrix_current_translate(f32 *src) {
    u8 scratch[0x30];
    void *dst;

    fn_80238FB4(scratch, src[0], src[1], src[2]);
    dst = matrix_stack_top;
    fn_80238B60(dst, scratch, dst);
    loaded_position_matrix = 5;
}

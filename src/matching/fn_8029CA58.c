typedef signed int s32;

extern unsigned char projection_2d[];
extern void *matrix_stack_top;
extern s32 loaded_projection;
extern s32 loaded_position_matrix;

extern void primitive_apply_pipeline_preset(s32 preset, s32 enabled);
extern void fn_80251F8C(void *state, s32 value);
extern void fn_80252100(void *resource, s32 mode);
extern void fn_80238C7C(void *source, void *destination);
extern void fn_80238C2C(void *destination, void *source);
extern void fn_80252150(void *resource, s32 mode);
extern void fn_80238B60(void *destination, void *source, void *out);
extern void fn_802521D8(void *state, s32 duration, s32 value);
extern void fn_802521A0(s32 mode);

void view_load_projection_lit(void) {
    unsigned char matrix[0x30];
    unsigned char *base = projection_2d;

    primitive_apply_pipeline_preset(7, 1);

    if (loaded_projection != 1) {
        fn_80251F8C(base + 0x40, 0);
        loaded_projection = 1;
    }

    if (loaded_position_matrix != 2) {
        fn_80252100(matrix_stack_top, 3);
        fn_80238C7C(matrix_stack_top, base + 0xB0);
        fn_80238C2C(base + 0xB0, base + 0xB0);
        fn_80252150(base + 0xB0, 3);
        fn_80238B60(base + 0xE0, base + 0xB0, matrix);
        fn_802521D8(matrix, 30, 0);
        fn_802521A0(3);
        loaded_position_matrix = 2;
    }
}

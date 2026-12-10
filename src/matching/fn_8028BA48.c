typedef signed int s32;
typedef float f32;
typedef f32 Fn8028BA48Matrix[3][4];

extern const f32 lbl_8034CF80;

extern void render_matrix_copy_current_out(void *matrix);
extern void fn_80238D74(void *matrix, s32 axis, f32 angle);
extern void fn_80238B60(void *destination, void *source, void *fallback);
extern void render_matrix_copy(void *destination, void *source);

void render_camera_roll_view(s32 angle) {
    Fn8028BA48Matrix matrix;
    Fn8028BA48Matrix rotation;

    render_matrix_copy_current_out(matrix);
    fn_80238D74(rotation, 0x5A, lbl_8034CF80 * (f32)-angle);
    fn_80238B60(rotation, matrix, matrix);
    render_matrix_copy(0, matrix);
}

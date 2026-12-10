typedef signed int s32;

extern unsigned char projection_2d[];
extern unsigned char position_matrix_2d[];
extern s32 loaded_projection;
extern s32 loaded_position_matrix;

extern void fn_80251F8C(void *state, s32 value);
extern void fn_80252100(void *resource, s32 mode);
extern void fn_802521A0(s32 mode);
extern void fn_8024E6DC(s32 value);

void view_load_screen_projection(void) {
    fn_80251F8C(projection_2d, 1);
    loaded_projection = 0;
    fn_80252100(position_matrix_2d, 0);
    fn_802521A0(0);
    fn_8024E6DC(0);
    loaded_position_matrix = 0;
}

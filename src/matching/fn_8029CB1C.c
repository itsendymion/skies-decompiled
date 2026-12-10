typedef signed int s32;

extern unsigned char model_projection[0x40];
extern void *matrix_stack_top;
extern s32 loaded_projection;
extern s32 loaded_position_matrix;

extern void fn_80251F8C(void *state, s32 value);
extern void fn_80252100(void *resource, s32 mode);
extern void fn_802521A0(s32 mode);
extern void fn_8024E6DC(s32 value);

void view_load_projection(void) {
    fn_80251F8C(model_projection, 0);
    loaded_projection = 1;
    fn_80252100(matrix_stack_top, 3);
    fn_802521A0(3);
    fn_8024E6DC(0);
    loaded_position_matrix = 1;
}

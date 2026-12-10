typedef signed int s32;

extern unsigned char model_projection[];
extern unsigned char identity_matrix[];
extern s32 loaded_projection;
extern s32 loaded_position_matrix;

extern void fn_80251F8C(void *state, s32 value);
extern void fn_80252100(void *resource, s32 mode);
extern void fn_802521A0(s32 mode);
extern void fn_8024E6DC(s32 value);

void view_load_projection_no_model(void) {
    if (loaded_projection != 1) {
        fn_80251F8C(model_projection, 0);
        loaded_projection = 1;
    }

    if (loaded_position_matrix != 3) {
        fn_80252100(identity_matrix, 6);
        fn_802521A0(6);
        fn_8024E6DC(0);
        loaded_position_matrix = 3;
    }
}

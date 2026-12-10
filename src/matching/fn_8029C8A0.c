typedef signed int s32;

extern unsigned char model_projection[];
extern unsigned char identity_matrix[];
extern unsigned char projected_texture_matrix[];
extern s32 loaded_projection;
extern s32 loaded_position_matrix;

extern void primitive_apply_pipeline_preset(s32 preset, s32 enabled);
extern void fn_80251F8C(void *state, s32 value);
extern void fn_80252100(void *resource, s32 mode);
extern void fn_80252150(void *resource, s32 mode);
extern void fn_802521D8(void *state, s32 duration, s32 value);
extern void fn_802521A0(s32 mode);

void view_load_projection_lit_no_model(void) {
    primitive_apply_pipeline_preset(7, 1);

    if (loaded_projection != 1) {
        fn_80251F8C(model_projection, 0);
        loaded_projection = 1;
    }

    if (loaded_position_matrix != 4) {
        fn_80252100(identity_matrix, 3);
        fn_80252150(identity_matrix, 3);
        fn_802521D8(projected_texture_matrix, 30, 0);
        fn_802521A0(3);
        loaded_position_matrix = 4;
    }
}

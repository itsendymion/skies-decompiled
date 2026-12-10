typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct RenderState {
    u8 pad_00[0x2A];
    u16 field_2A;
} RenderState;

extern RenderState render_state_current;
extern u32 z_compare_before_texture;
extern u32 alpha_compare_0;
extern u32 alpha_compare_1;
extern u32 z_compare_before_texture_no_alpha;
extern u32 alpha_compare_0_no_alpha;
extern u32 alpha_compare_1_no_alpha;
extern u8 alpha_ref_0;
extern u8 alpha_ref_1;
extern u8 alpha_ref_0_no_alpha;
extern u32 alpha_compare_op;
extern u32 alpha_compare_op_no_alpha;
extern u8 alpha_ref_1_no_alpha;

extern void fn_8024DA9C(u32 stage, u32 color_operation, u32 alpha_operation,
                        u32 color_input, u32 alpha_input, u32 constant);
extern void fn_8024DD6C(u32 value);
extern void fn_80251778(u32 value);
extern void fn_802515A0(u32 stage, u32 coordinate, u32 texture_map,
                        u32 color_channel);
extern void fn_80251430(u32 stage, u32 coordinate, u32 texture_map,
                        u32 color_channel, u32 enable);
extern void fn_802513DC(u32 stage, u32 raster_selection, u32 texture_selection);
extern void fn_80251138(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_802511C0(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                        u32 arg5);
extern void fn_8025117C(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_80251228(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                        u32 arg5);
extern void fn_80251B38(u32 value);
extern void fn_802514C8(u32 comparison_0, u8 reference_0, u32 operation,
                        u32 comparison_1, u8 reference_1);

void tev_setup_dual_sample_lit_textured(int arg0, int arg1) {
    if (render_state_current.field_2A == 1) {
        arg0 = 0;
    }

    fn_8024DD6C(3);
    if (arg1 == 0) {
        fn_8024DA9C(0, 1, 5, 60, 0, 125);
        fn_8024DA9C(1, 1, 6, 60, 0, 125);
        fn_8024DA9C(2, 1, 4, 60, 0, 125);
    } else {
        fn_8024DA9C(0, 1, 4, 60, 0, 125);
        fn_8024DA9C(1, 1, 5, 60, 0, 125);
        fn_8024DA9C(2, 0, 1, 30, 0, 125);
    }

    fn_80251778(4);
    fn_802515A0(0, 0, 1, 255);
    fn_802515A0(1, 1, 1, 255);
    fn_802515A0(2, 255, 255, 4);
    fn_802515A0(3, 2, 0, 255);
    fn_80251430(1, 2, 0, 0, 1);
    fn_802513DC(1, 0, 1);

    fn_80251138(0, 15, 15, 15, 8);
    fn_802511C0(0, 0, 0, 0, 1, 0);
    fn_80251138(1, 8, 15, 15, 0);
    fn_802511C0(1, 0, 0, 0, 1, 0);
    fn_80251138(2, 15, 10, 0, 15);
    fn_802511C0(2, 0, 0, 1, 1, 0);
    fn_80251138(3, 15, 8, 0, 15);
    fn_802511C0(3, 0, 0, 0, 1, 0);

    if (arg0) {
        fn_80251B38(z_compare_before_texture & 0xFF);
        fn_802514C8(alpha_compare_0, alpha_ref_0, alpha_compare_op,
                    alpha_compare_1, alpha_ref_1);
    } else {
        fn_80251B38(z_compare_before_texture_no_alpha & 0xFF);
        fn_802514C8(alpha_compare_0_no_alpha, alpha_ref_0_no_alpha, alpha_compare_op_no_alpha,
                    alpha_compare_1_no_alpha, alpha_ref_1_no_alpha);
    }

    fn_8025117C(0, 7, 7, 7, 7);
    fn_80251228(0, 0, 0, 0, 1, 0);
    fn_8025117C(1, 4, 7, 7, 0);
    fn_80251228(1, 0, 0, 0, 1, 0);
    fn_8025117C(2, 7, 7, 7, 0);
    fn_80251228(2, 0, 0, 0, 1, 0);
    fn_8025117C(3, 7, 4, 0, 7);
    fn_80251228(3, 0, 0, 0, 1, 0);
}

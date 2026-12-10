typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 render_state_current[];
extern u32 z_compare_before_texture;
extern int alpha_compare_0;
extern int alpha_compare_1;
extern int z_compare_before_texture_no_alpha;
extern int alpha_compare_0_no_alpha;
extern int alpha_compare_1_no_alpha;
extern u8 alpha_ref_0;
extern int alpha_compare_op;
extern u8 alpha_ref_1;
extern u8 alpha_ref_0_no_alpha;
extern int alpha_compare_op_no_alpha;
extern u8 alpha_ref_1_no_alpha;

extern void fn_80251778(u32 value);
extern void fn_802515A0(u32 stage, u32 coordinate, u32 texture_map,
                        u32 color_channel);
extern void fn_80251138(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_802511C0(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                        u32 arg5);
extern void fn_8025117C(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_80251B38(u32 value);
extern void fn_802514C8(u32 comparison_0, u8 reference_0, u32 operation,
                        u32 comparison_1, u8 reference_1);
extern void fn_80251228(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                        u32 arg5);

void tev_setup_textured_plus_second_colour(int arg0) {
    if (*(u16 *)(render_state_current + 0x2A) == 1) {
        arg0 = 0;
    }

    fn_80251778(2);
    fn_802515A0(0, 0, 0, 4);
    fn_802515A0(1, 0xff, 0xff, 5);
    fn_80251138(0, 15, 8, 10, 15);
    fn_802511C0(0, 0, 0, 0, 1, 0);
    fn_80251138(1, 10, 15, 15, 0);
    fn_802511C0(1, 0, 0, 0, 1, 0);
    if (arg0) {
        fn_8025117C(0, 7, 4, 5, 7);
        fn_80251B38(z_compare_before_texture & 0xFF);
        fn_802514C8(alpha_compare_0, alpha_ref_0, alpha_compare_op,
                    alpha_compare_1, alpha_ref_1);
    } else {
        fn_8025117C(0, 6, 7, 7, 7);
        fn_80251B38(z_compare_before_texture_no_alpha & 0xFF);
        fn_802514C8(alpha_compare_0_no_alpha, alpha_ref_0_no_alpha, alpha_compare_op_no_alpha,
                    alpha_compare_1_no_alpha, alpha_ref_1_no_alpha);
    }
    fn_80251228(0, 0, 0, 0, 1, 0);
    fn_8025117C(1, 7, 7, 7, 0);
    fn_80251228(1, 0, 0, 0, 1, 0);
}

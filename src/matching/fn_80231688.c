typedef unsigned int u32;

extern void fn_8024DD6C(u32 value);
extern void fn_8024DA9C(u32 stage, u32 color_operation, u32 alpha_operation,
                        u32 color_input, u32 alpha_input, u32 constant);
extern void fn_80251778(u32 value);
extern void fn_802515A0(u32 stage, u32 coordinate, u32 texture_map,
                        u32 color_channel);
extern void fn_80251304(u32 stage, u32 selection);
extern void fn_80251138(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_802511C0(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                        u32 arg5);
extern void fn_8025117C(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_80251228(u32 index, u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                        u32 arg5);
extern void fn_80251B38(u32 value);
extern void fn_802514C8(u32 comparison_0, u32 reference_0, u32 operation,
                        u32 comparison_1, u32 reference_1);

void chunk_draw_setup_translucent_tev(int arg0) {
    fn_8024DD6C(1);
    fn_8024DA9C(0, 1, 4, 60, 0, 125);
    fn_80251778(2);
    fn_802515A0(0, 0, 0, 5);
    fn_80251304(0, 0);
    fn_80251138(0, 15, 14, 8, 15);
    fn_802511C0(0, 0, 0, 0, 1, 0);
    fn_8025117C(0, 7, 4, 5, 7);
    fn_80251228(0, 0, 0, 0, 1, 0);
    fn_802515A0(1, 0xff, 0xff, 4);
    fn_80251138(1, 15, 0, 10, 15);
    fn_802511C0(1, 0, 0, 0, 1, 0);
    fn_8025117C(1, 7, 0, 5, 7);
    fn_80251228(1, 0, 0, 0, 1, 0);

    if (arg0 == 1) {
        fn_80251B38(0);
        fn_802514C8(4, 0, 0, 7, 0);
    } else {
        fn_80251B38(1);
        fn_802514C8(7, 0, 0, 7, 0);
    }
}

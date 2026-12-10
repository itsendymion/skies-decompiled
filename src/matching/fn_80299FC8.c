typedef unsigned int u32;

extern void fn_8024DA9C(
    u32 stage,
    u32 color_operation,
    u32 alpha_operation,
    u32 color_input,
    u32 alpha_input,
    u32 constant
);
extern void fn_8024DD6C(u32 value);
extern void fn_80251778(u32 value);
extern void fn_802515A0(
    u32 stage,
    u32 coordinate,
    u32 texture_map,
    u32 color_channel
);
extern void fn_80251430(
    u32 stage,
    u32 coordinate,
    u32 texture_map,
    u32 color_channel,
    u32 enable
);
extern void fn_802513DC(
    u32 stage,
    u32 raster_selection,
    u32 texture_selection
);
extern void fn_80251138(
    u32 index,
    u32 arg1,
    u32 arg2,
    u32 arg3,
    u32 arg4
);
extern void fn_802511C0(
    u32 index,
    u32 arg1,
    u32 arg2,
    u32 arg3,
    u32 arg4,
    u32 arg5
);
extern void fn_8025117C(
    u32 index,
    u32 arg1,
    u32 arg2,
    u32 arg3,
    u32 arg4
);
extern void fn_80251228(
    u32 index,
    u32 arg1,
    u32 arg2,
    u32 arg3,
    u32 arg4,
    u32 arg5
);

void tev_setup_dual_sample_lit(void) {
    fn_8024DA9C(0, 1, 4, 60, 0, 125);
    fn_8024DA9C(1, 1, 5, 60, 0, 125);
    fn_8024DD6C(2);
    fn_80251778(3);
    fn_802515A0(0, 0, 1, 255);
    fn_802515A0(1, 1, 1, 255);
    fn_802515A0(2, 255, 255, 4);
    fn_80251430(1, 2, 0, 0, 1);
    fn_802513DC(1, 0, 1);
    fn_80251138(0, 15, 15, 15, 8);
    fn_802511C0(0, 0, 0, 0, 1, 0);
    fn_80251138(1, 8, 15, 15, 0);
    fn_802511C0(1, 0, 0, 0, 1, 0);
    fn_80251138(2, 15, 10, 0, 15);
    fn_802511C0(2, 0, 0, 1, 1, 0);
    fn_8025117C(0, 7, 7, 7, 7);
    fn_80251228(0, 0, 0, 0, 1, 0);
    fn_8025117C(1, 4, 7, 7, 0);
    fn_80251228(1, 0, 0, 0, 1, 0);
    fn_8025117C(2, 7, 7, 7, 0);
    fn_80251228(2, 0, 0, 0, 1, 0);
}

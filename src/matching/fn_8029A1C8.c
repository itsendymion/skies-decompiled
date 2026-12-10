typedef unsigned int u32;

extern void fn_802515A0(
    u32 stage,
    u32 coordinate,
    u32 texture_map,
    u32 color_channel
);
extern void fn_80251778(u32 value);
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

void tev_setup_untextured_doubled(int arg0) {
    fn_802515A0(0, 0xff, 0xff, 4);
    fn_80251778(1);
    fn_80251138(0, 10, 15, 15, 15);
    fn_802511C0(0, 0, 0, 1, 1, 0);
    if (arg0) {
        fn_8025117C(0, 5, 7, 7, 7);
    } else {
        fn_8025117C(0, 6, 7, 7, 7);
    }
    fn_80251228(0, 0, 0, 0, 1, 0);
}

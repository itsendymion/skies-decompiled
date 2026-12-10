typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern void fn_8024FA9C(u32 value);
extern void fn_8024FAE0(s32 slot, u8 value, u32 arg2, u32 mode,
                        u32 arg4, u32 arg5, s32 arg6);

void material_set_unlit_channels(u32 unused, u32 selector, s32 mode) {
    u32 value0;
    s32 value1;
    s32 value2;

    switch (mode) {
    case 0:
        value0 = 0;
        value1 = 0;
        value2 = 0;
        fn_8024FA9C(1);
        break;
    case 1:
        value0 = 1;
        value1 = 1;
        value2 = 1;
        fn_8024FA9C(2);
        break;
    case 2:
        value0 = 1;
        value1 = 0;
        value2 = 1;
        fn_8024FA9C(1);
        break;
    }

    switch ((u8)selector) {
    case 0x29:
    case 0x2B:
        fn_8024FAE0(0, value0, 0, 0, value2, 2, 2);
        fn_8024FAE0(2, 0, 0, 0, value2, 2, 0);
        if (value1 != 0) {
            fn_8024FAE0(1, value0, 0, 0, value2, 2, 0);
            fn_8024FAE0(3, 0, 0, 0, value2, 2, 0);
        }
        break;

    case 0x22:
    case 0x24:
        fn_8024FAE0(0, value0, 0, 0, value2, 0, 2);
        fn_8024FAE0(2, 0, 0, 0, value2, 0, 0);
        if (value1 != 0) {
            fn_8024FAE0(1, value0, 0, 0, value2, 0, 2);
            fn_8024FAE0(3, 0, 0, 0, value2, 0, 2);
        } else {
            fn_8024FAE0(1, 0, 0, 0, 0, 0, 2);
            fn_8024FAE0(3, 0, 0, 0, 0, 0, 2);
        }
        break;

    case 0x23:
    case 0x2A:
        fn_8024FAE0(0, 0, 0, 1, value2, 2, 2);
        fn_8024FAE0(2, 0, 0, 1, value2, 2, 2);
        fn_8024FAE0(1, 0, 0, 0, 0, 0, 2);
        fn_8024FAE0(3, 0, 0, 0, value2, 0, 2);
        break;
    }
}

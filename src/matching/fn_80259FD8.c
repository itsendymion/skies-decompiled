typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 fn_80259E7C(void);
extern s32 fn_80257138(void);
extern u8 fn_80259480(s32 arg0, s32 arg1, u32 *arg2, s32 arg3);

s32 fn_80259FD8(s32 unused, s32 arg1, u32 *arg2) {
    u32 value;
    u8 result;

    if (fn_80259E7C() == 0) {
        return 1;
    }

    if (fn_80257138() == 0) {
        return 1;
    }

    value = *arg2;
    result = fn_80259480(0xD1, 0, &value, arg1);
    *arg2 = value;

    switch (result) {
    case 0:
        return 0;
    case 2:
        return 2;
    default:
        return 1;
    }
}

typedef signed int s32;
typedef unsigned char u8;

extern s32 fn_80257138(void);
extern u8 fn_80259490(s32 arg0, s32 arg1);

s32 fn_80259E98(s32 arg0) {
    u8 result;

    if (fn_80257138() == 0) {
        return 1;
    }

    result = fn_80259490(0xD3, arg0);
    switch (result) {
    case 0:
        return 0;
    case 2:
        return 2;
    default:
        return 1;
    }
}

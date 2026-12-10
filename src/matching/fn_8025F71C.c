typedef signed int s32;
typedef unsigned int u32;

extern s32 lbl_80347C18;
extern s32 fn_80264E10(u32 size);
extern s32 fn_80264E80(s32 argument, u32 value);
extern s32 fn_80259F1C(s32 first, s32 second, u32 *value, s32 fourth);

s32 fn_8025F71C(s32 first, s32 second, u32 *value, s32 fourth) {
    s32 result = 0;

    if (lbl_80347C18 == 0) {
        result = fn_80264E10(0xE100);
        if (result == 0) {
            lbl_80347C18 = 1;
        }
    }

    if (result != 0) {
        return 1;
    }

    if (fn_80264E80(second, *value) != 0) {
        *value = 0;
        return 1;
    }

    fn_80259F1C(first, second, value, fourth);
    return 0;
}

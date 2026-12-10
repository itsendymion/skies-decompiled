typedef float f32;
typedef signed short s16;

extern f32 lbl_803487D8;
extern f32 lbl_803487E0;

void fade_value_select_start(f32 *dst, s16 value) {
    if (value != 0) {
        *dst = lbl_803487E0;
        return;
    }

    *dst = lbl_803487D8;
}

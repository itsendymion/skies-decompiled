typedef int s32;
typedef float f32;

/* 10430.381 = 65536 / (2 * pi) */
extern f32 lbl_80348A1C;
extern double fn_802629B0(f32, f32);

/* Heading from (arg0, arg1) to (arg2, arg3) in the XZ plane, in
   65536-per-turn angle units. */
s32 heading_between_xz_points(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 angle = fn_802629B0(arg2 - arg0, arg3 - arg1);

    return (s32)(lbl_80348A1C * angle);
}

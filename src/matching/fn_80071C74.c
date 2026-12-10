typedef int s32;
typedef float f32;

extern f32 lbl_80348A1C;
extern double fn_802629B0(f32, f32);

/* Heading from the position at arg0 + 0x1C/+0x24 to (arg1, arg2), in
   65536-per-turn angle units. */
s32 battle_heading_to_point(f32 *arg0, f32 arg1, f32 arg2) {
    f32 angle = fn_802629B0(arg1 - arg0[7], arg2 - arg0[9]);

    return (s32)(lbl_80348A1C * angle);
}

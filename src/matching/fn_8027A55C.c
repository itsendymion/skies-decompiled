typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern const f64 lbl_8034CDB8;
extern const f32 lbl_8034CDC0;
extern const f32 lbl_8034CDC4;

f64 fn_802629F0(f64 base, f64 exponent);

u32 fn_8027A55C(s32 value) {
    return (u32)(lbl_8034CDC4 *
                 (f32)fn_802629F0(lbl_8034CDB8, lbl_8034CDC0 * value));
}

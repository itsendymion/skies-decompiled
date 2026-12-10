typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

extern const f32 lbl_80348D88;

f32 byte_offset_from_255_scaled(u8 value) {
    s32 offset = value - 255;

    return lbl_80348D88 * (f32)offset;
}

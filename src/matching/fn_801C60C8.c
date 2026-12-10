typedef float f32;

extern f32 lbl_8034BBE0;
extern f32 lbl_8034BBF8;

/*
 * Returns value + delta, clamped to 0.0 when moving up (delta >= 0) and to
 * -1.0 when moving down (delta < 0).
 */
f32 fade_value_add_clamped(f32 value, f32 delta) {
    value += delta;

    if (delta >= lbl_8034BBE0) {
        if (value > lbl_8034BBE0) {
            return lbl_8034BBE0;
        }
    }
    if (!(delta < *(f32 *)((char *)&lbl_8034BBE0))) {
        return value;
    }
    /* lbl_8034BBF8 = -1.0f; lbl_8034BBE0 = 0.0f. */
    if (value < lbl_8034BBF8) {
        return lbl_8034BBF8;
    }
    return value;
}

typedef float f32;
typedef signed short s16;

extern f32 lbl_803487DC;

int fade_value_step_toward_zero(f32 *value, s16 steps) {
    if (steps == 0) {
        return 0;
    }

    *value += lbl_803487DC / (f32)steps;

    if (*value >= 0.0f) {
        *value = 0.0f;
        return 0;
    }

    return 1;
}

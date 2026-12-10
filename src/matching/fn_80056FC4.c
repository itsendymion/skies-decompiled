typedef float f32;
typedef signed short s16;

int fade_value_step_toward_minus_one(f32 *value, s16 steps) {
    if (steps == 0) {
        return 0;
    }

    *value -= 1.0f / (f32)steps;

    if (*value <= -1.0f) {
        *value = -1.0f;
        return 0;
    }

    return 1;
}

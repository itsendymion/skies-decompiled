typedef float f32;

extern const f32 lbl_803488AC;

int float_step_toward_limit(f32 *current, f32 limit, f32 delta) {
    *current += delta;

    if (delta > lbl_803488AC) {
        if (*current >= limit) {
            *current = limit;
            return 1;
        }
    } else {
        if (*current <= limit) {
            *current = limit;
            return 1;
        }
    }

    return 0;
}

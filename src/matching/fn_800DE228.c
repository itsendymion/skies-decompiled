typedef float f32;

extern f32 lbl_80349698;
extern f32 lbl_8034969C;
extern f32 fade_value_add_clamped(f32 value, f32 delta);

int unit_value_step_to_end(f32 *value, f32 delta) {
    int result = 1;
    f32 next;

    if (value != 0) {
        result = 0;
        next = fade_value_add_clamped(*value, delta);

        if (lbl_80349698 == delta) {
            result = 1;
            goto writeback;
        }
        if (delta < lbl_80349698) {
            if (next <= lbl_8034969C) {
                next = lbl_8034969C;
                result = 1;
                goto writeback;
            }
        }
        if (delta > *(f32 *)((char *)&lbl_80349698)) {
            f32 positive_limit;

            positive_limit = *(f32 *)((char *)&lbl_80349698);
            if (next >= positive_limit) {
                next = positive_limit;
                result = 1;
            }
        }
writeback:
        *value = next;
    }

    return result;
}

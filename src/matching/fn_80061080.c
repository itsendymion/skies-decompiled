typedef float f32;

extern f32 lbl_803488AC;
extern f32 lbl_803488C4;
extern f32 lbl_803488D0;
extern f32 lbl_803488D4;

/*
 * Bring two headings (degrees) into a common range: when they are more
 * than 180 apart, rewrite values above 180 in place as value - 360.
 * The only caller ignores the return value.
 */
int battle_headings_to_common_range(f32 *lhs, f32 *rhs) {
    f32 rhs_value = rhs[0];
    f32 lhs_value = lhs[0];
    f32 delta = rhs_value - lhs_value;

    if (delta < lbl_803488AC) {
        /* -1.0: absolute difference. */
        delta *= lbl_803488D0;
    }

    if (delta > lbl_803488C4) {
        if (lhs_value > lbl_803488C4) {
            /* value - 360. */
            lhs[0] = -(lbl_803488D4 - lhs_value);
        }

        rhs_value = rhs[0];
        if (rhs_value > lbl_803488C4) {
            rhs[0] = -(lbl_803488D4 - rhs_value);
        }

        if (rhs[0] > lhs[0]) {
            return 1;
        }
        return 0;
    }

    return rhs_value < lhs_value;
}

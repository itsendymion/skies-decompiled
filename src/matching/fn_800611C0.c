typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_803488AC;

extern void battle_vector_copy(Vec3f *src, Vec3f *dst);

int vec3_step_toward_target(Vec3f *current, Vec3f *target, Vec3f *delta) {
    Vec3f limit;
    int matched = 0;
    int i;

    if (delta->x == lbl_803488AC) {
        current->x = target->x;
    }
    if (delta->y == lbl_803488AC) {
        current->y = target->y;
    }
    if (delta->z == lbl_803488AC) {
        current->z = target->z;
    }

    if (current->x == target->x && current->z == target->z && current->y == target->y) {
        return 1;
    }

    battle_vector_copy(target, &limit);

    {
        f32 *delta_it = (f32 *)(delta + 1);
        f32 *current_it = (f32 *)(current + 1);
        f32 *limit_it = (f32 *)(&limit + 1);

        for (i = 0; i < 3; i++) {
            f32 value;

            limit_it--;
            value = *(current_it - 1) + *(delta_it - 1);
            *--current_it = value;

            if (*--delta_it > lbl_803488AC) {
                if (*current_it >= *limit_it) {
                    *current_it = *limit_it;
                }
            } else {
                if (*current_it <= *limit_it) {
                    *current_it = *limit_it;
                }
            }
        }
    }

    if (current->x == target->x && current->z == target->z && current->y == target->y) {
        matched = 1;
    }

    return matched;
}

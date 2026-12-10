typedef float f32;
typedef unsigned char u8;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_803488AC;

int vec3_step_xz_toward_targets(Vec3f *current, Vec3f *delta, f32 target_x, f32 target_z) {
    Vec3f limit;
    f32 *delta_it;
    f32 *current_it;
    f32 *limit_it;
    int i;
    int j;
    u8 matched = 0;

    if (delta->x == lbl_803488AC) {
        current->x = target_x;
    }
    if (delta->z == lbl_803488AC) {
        current->z = target_z;
    }

    if (current->x == target_x && current->z == target_z) {
        return 1;
    }

    limit.x = target_x;
    limit.y = lbl_803488AC;
    limit.z = target_z;

    delta_it = (f32 *)(delta + 1);
    current_it = (f32 *)(current + 1);
    limit_it = (f32 *)(&limit + 1);

    i = 3;
    for (j = 0; j < 3; j++) {
        f32 value;

        i--;
        delta_it--;
        current_it--;
        limit_it--;

        if (i == 1) {
            continue;
        }

        value = *current_it + *delta_it;
        *current_it = value;

        if (*delta_it > lbl_803488AC) {
            if (*current_it >= *limit_it) {
                *current_it = *limit_it;
            }
        } else {
            if (*current_it <= *limit_it) {
                *current_it = *limit_it;
            }
        }
    }

    if (current->x == target_x && current->z == target_z) {
        matched = 1;
    }

    return matched;
}

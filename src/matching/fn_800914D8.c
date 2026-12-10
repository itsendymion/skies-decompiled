typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_80348B58;
extern const f32 lbl_80348B80;
extern const f32 lbl_80348B88;

extern f32 math_signed_sqrt(double value);
extern f32 vector_normalise(Vec3f *vector);

#pragma fp_contract on
int vector_step_toward(Vec3f *current, Vec3f *target, f32 rate, f32 distance_limit)
{
    Vec3f delta;
    f32 distance;
    f32 difference;
    int reached;

    delta.x = target->x - current->x;
    delta.y = target->y - current->y;
    delta.z = target->z - current->z;

    if (delta.x != 0.0f ||
        delta.y != 0.0f ||
        delta.z != 0.0f) {
        distance = math_signed_sqrt(delta.x * delta.x +
                               delta.y * delta.y +
                               delta.z * delta.z);
        distance /= distance_limit;
        if (lbl_80348B80 > distance) {
            rate *= distance;
            if (lbl_80348B88 > rate) {
                rate = lbl_80348B88;
            }
        }

        vector_normalise(&delta);

        reached = 0;
        current->x += delta.x * rate;
        difference = target->x - current->x;
        if (lbl_80348B58 >= difference * delta.x) {
            current->x = target->x;
            reached = 1;
        }

        current->y += delta.y * rate;
        difference = target->y - current->y;
        if (lbl_80348B58 >= difference * delta.y) {
            current->y = target->y;
            reached += 1;
        }

        current->z += delta.z * rate;
        difference = target->z - current->z;
        if (lbl_80348B58 >= difference * delta.z) {
            current->z = target->z;
            reached += 1;
        }

        return reached == 3;
    }

    current->x = target->x;
    current->y = target->y;
    current->z = target->z;
    return 1;
}

#pragma fp_contract reset

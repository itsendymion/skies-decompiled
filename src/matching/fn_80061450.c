typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_803488CC;

void vec3_scaled_gap_reduce(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
    f32 current_x;
    f32 target_x;
    f32 difference_x;
    f32 amount_x;
    f32 current_y;
    f32 target_y;
    f32 difference_y;
    f32 amount_y;
    f32 current_z;
    f32 target_z;
    f32 difference_z;
    f32 amount_z;

    target_x = arg1->x;
    current_x = arg0->x;
    difference_x = target_x - current_x;
    amount_x = __fabs(difference_x * lbl_803488CC);
    if (target_x > current_x) {
        arg2->x = target_x - amount_x;
    } else {
        arg2->x = current_x - amount_x;
    }

    target_y = arg1->y;
    current_y = arg0->y;
    difference_y = target_y - current_y;
    amount_y = __fabs(difference_y * lbl_803488CC);
    if (target_y > current_y) {
        arg2->y = target_y - amount_y;
    } else {
        arg2->y = current_y - amount_y;
    }

    target_z = arg1->z;
    current_z = arg0->z;
    difference_z = target_z - current_z;
    amount_z = __fabs(difference_z * lbl_803488CC);
    if (target_z > current_z) {
        arg2->z = target_z - amount_z;
    } else {
        arg2->z = current_z - amount_z;
    }
}

typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern void battle_vector_subtract(f32 *arg0, f32 *arg1, f32 *arg2);
extern f32 lbl_80348A18;

void vec3_pair_move_toward_each_other(Vec3 *arg0, Vec3 *arg1, f32 scale) {
    Vec3 first;
    Vec3 second;

    battle_vector_subtract(&arg0->x, &arg1->x, &first.x);
    battle_vector_subtract(&arg1->x, &arg0->x, &second.x);

    first.x = lbl_80348A18 * (scale * first.x);
    second.x = lbl_80348A18 * (scale * second.x);
    first.y = lbl_80348A18 * (scale * first.y);
    second.y = lbl_80348A18 * (scale * second.y);
    first.z = lbl_80348A18 * (scale * first.z);
    second.z = lbl_80348A18 * (scale * second.z);

    arg0->x += first.x;
    arg0->y += first.y;
    arg0->z += first.z;
    arg1->x += second.x;
    arg1->y += second.y;
    arg1->z += second.z;
}

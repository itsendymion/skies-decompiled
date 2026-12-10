typedef signed char s8;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

extern const f32 lbl_80348A20;
/* 1e-5 */
extern const f32 lbl_80348A24;
/* -1e-5 */
extern const f32 lbl_80348A28;

extern void direction_to_angles(void *arg0, f32 *arg1);

/* Converts the direction arg2 - arg1 into angles (direction_to_angles), first
   snapping components within +-1e-5 to zero. */
void direction_angles_from_a_to_b(void *arg0, Vec3 *arg1, Vec3 *arg2) {
    Vec3 sp8;
    f32 *ptr;
    s8 i;

    ptr = &sp8.x;
    i = 0;
    sp8.x = arg2->x - arg1->x;
    sp8.y = arg2->y - arg1->y;
    sp8.z = arg2->z - arg1->z;

    while (i < 3) {
        if ((*ptr < lbl_80348A24) && (*ptr > lbl_80348A28)) {
            *ptr = lbl_80348A20;
        }
        ptr++;
        i++;
    }

    direction_to_angles(arg0, &sp8.x);
}

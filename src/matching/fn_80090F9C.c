typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern void angle_pitch_and_yaw_of_vector(void *arg0, Vec3f *delta);

/* Converts the direction arg1 - arg2 into a three-word rotation in arg0. */
void camera_rotation_from_points(void *arg0, Vec3f *arg1, Vec3f *arg2) {
    Vec3f delta;

    delta.x = arg1->x - arg2->x;
    delta.y = arg1->y - arg2->y;
    delta.z = arg1->z - arg2->z;
    angle_pitch_and_yaw_of_vector(arg0, &delta);
}

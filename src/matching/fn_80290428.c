typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

void geometry_bounds_of_eight_points(const Vec3 *points, Vec3 *minimum, Vec3 *maximum) {
    int i;

    minimum->x = points[0].x;
    minimum->y = points[0].y;
    minimum->z = points[0].z;
    maximum->x = points[0].x;
    maximum->y = points[0].y;
    maximum->z = points[0].z;

    for (i = 1; i < 8; i++) {
        if (points[i].x < minimum->x) {
            minimum->x = points[i].x;
        }
        if (points[i].y < minimum->y) {
            minimum->y = points[i].y;
        }
        if (points[i].z < minimum->z) {
            minimum->z = points[i].z;
        }
        if (points[i].x > maximum->x) {
            maximum->x = points[i].x;
        }
        if (points[i].y > maximum->y) {
            maximum->y = points[i].y;
        }
        if (points[i].z > maximum->z) {
            maximum->z = points[i].z;
        }
    }
}

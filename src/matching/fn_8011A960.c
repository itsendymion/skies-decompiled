typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

void point_difference(Vec3 *out, const Vec3 *left, const Vec3 *right) {
    float x_left;
    float y_left;
    float z_left;
    float x_right;
    float y_right;
    float z_right;

    z_left = left->z;
    z_right = right->z;
    y_left = left->y;
    y_right = right->y;
    x_left = left->x;
    x_right = right->x;

    out->z = z_left - z_right;
    out->y = y_left - y_right;
    out->x = x_left - x_right;
}

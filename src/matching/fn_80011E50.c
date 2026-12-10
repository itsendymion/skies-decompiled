typedef unsigned char u8;
typedef struct Vec3 {
    float x, y, z;
} Vec3;
extern unsigned char battle_camera_globals[];
extern float lbl_803481B8, lbl_803481BC, lbl_803481C0, lbl_803481C8, lbl_803481CC, lbl_80348200;
extern void battle_vector_copy(const void *, Vec3 *);
extern void battle_vector_copy_words(const void *, Vec3 *);
extern float battle_distance_3d(const Vec3 *, const Vec3 *);

int battle_camera_axis_boundary_adjust(Vec3 *point, float *result, u8 axis)
{
    Vec3 origin, direction, projected, rotation;
    float coordinate;
    float distance;
    float adjustment;
    battle_vector_copy(battle_camera_globals + 0x4C, &origin);
    battle_vector_copy_words(battle_camera_globals + 0x64, &rotation);
    battle_vector_copy(battle_camera_globals + 0x58, &direction);
    battle_vector_copy(point, &projected);
    switch (axis) {
    case 0:
        projected.z = origin.z;
        coordinate = point->x;
        if (coordinate < lbl_803481B8 && origin.x <= coordinate) {
            *result = lbl_803481CC;
            return 1;
        }
        if (coordinate > lbl_803481B8 && origin.x >= coordinate) {
            *result = lbl_803481CC;
            return 1;
        }
        break;
    case 1:
        projected.x = origin.x;
        coordinate = point->z;
        if (coordinate < lbl_803481B8 && origin.z <= coordinate) {
            *result = lbl_803481CC;
            return 1;
        }
        if (coordinate > lbl_803481B8 && origin.z >= coordinate) {
            *result = lbl_803481CC;
            return 1;
        }
        break;
    }
    projected.y = origin.y;
    distance = battle_distance_3d(&origin, &projected) - lbl_803481BC;
    if (distance < lbl_803481B8) {
        distance = lbl_80348200;
    }
    distance /= lbl_803481BC;
    adjustment = -(lbl_803481C8 - distance);
    if (adjustment < lbl_80348200) {
        *result = lbl_803481C0 * adjustment;
        return 1;
    }
    return 0;
}

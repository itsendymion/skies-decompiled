typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 origin, direction; } Ray;
typedef struct { int x, y, z; } Angles;

extern unsigned char battle_camera_globals[];
extern float lbl_803481B8, lbl_803481CC, lbl_803481F0;
extern void battle_vector_copy(const Vec3 *, Vec3 *);
extern void battle_vector_subtract_second(const Vec3 *, const Vec3 *, Vec3 *);
extern float geometry_point_line_distance(Vec3 *, Ray *, Vec3 *);
extern float battle_distance_3d(const Vec3 *, const Vec3 *);
extern void direction_angles_from_a_to_b(Angles *, const Vec3 *, const Vec3 *);
extern float u16_scale_to_float_wrapped(int);

static inline void copy_vector(const Vec3 *source, Vec3 *dest) {
    float x = source->x;
    float y = source->y;
    float z = source->z;
    dest->x = x;
    dest->y = y;
    dest->z = z;
}

int battle_camera_projected_distance(Vec3 *point, Vec3 *other, float *output, Vec3 *reference)
{
    Ray ray;
    Vec3 target, nearest, base, delta;
    Angles other_angle, point_angle;
    float distance, projection, angle;

    if (reference != 0) {
        battle_vector_copy(reference, &base);
    } else {
        battle_vector_copy((Vec3 *)(battle_camera_globals + 0x4C), &base);
    }
    base.y = point->y;
    copy_vector(&base, &ray.origin);
    battle_vector_subtract_second(&base, point, &delta);
    copy_vector(&delta, &ray.direction);
    target.x = other->x;
    target.y = other->y;
    target.z = other->z;
    projection = geometry_point_line_distance(&target, &ray, &nearest);
    distance = battle_distance_3d(&base, other);
    if (distance <= battle_distance_3d(&base, point)) {
        direction_angles_from_a_to_b(&other_angle, other, &base);
        direction_angles_from_a_to_b(&point_angle, point, &base);
        angle = u16_scale_to_float_wrapped(other_angle.y);
        angle -= u16_scale_to_float_wrapped(point_angle.y);
        if (angle < lbl_803481B8) {
            angle = lbl_803481CC * angle;
        }
        if (angle < lbl_803481F0) {
            *output = projection;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}

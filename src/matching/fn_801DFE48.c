#pragma fp_contract on

typedef float f32;
typedef signed int s32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

/* Axis-aligned box: minimum corner, maximum corner, attenuation radius. */
typedef struct Box {
    Vec3 min;
    Vec3 max;
    f32 radius;
} Box;

/* A point and a direction (ray) or a point and a normal (plane). */
typedef struct Plane {
    Vec3 point;
    Vec3 normal;
} Plane;

/*
 * Six face planes of the box. The table's normals are fixed; the planes are
 * re-anchored at the box corners on every call. Entries 0-3 are the x/z faces
 * (min x, min z, max x, max z), entries 4-5 the y faces (min y, max y).
 */
extern Plane box_attenuation_face_planes[];
extern const f32 lbl_8034BF28;
extern const f32 lbl_8034BF54;

extern f32 geometry_parallel_planes_distance(const Plane *ray, const Plane *plane, Vec3 *out);
extern f32 math_signed_sqrt(double value);

/* Linear falloff of the distance between point and the face hit over radius. */
static inline f32 attenuation(const Vec3 *point, f32 x, f32 y, f32 z, const Box *box)
{
    f32 dy;
    f32 dz;
    f32 dx;
    f32 distance;

    dx = point->x - x;
    dy = point->y - y;
    dz = point->z - z;
    distance = math_signed_sqrt(dx * dx + dy * dy + dz * dz);
    if (box->radius > distance) {
        return (box->radius - distance) / box->radius;
    }
    return lbl_8034BF28;
}

/* Same falloff for a y-face hit; the vertical difference is written inline. */
static inline f32 attenuation_y(const Vec3 *point, f32 x, f32 y, f32 z, const Box *box)
{
    f32 dz;
    f32 dx;
    f32 distance;

    dx = point->x - x;
    dz = point->z - z;
    distance = math_signed_sqrt(dx * dx + (point->y - y) * (point->y - y) + dz * dz);
    if (box->radius > distance) {
        return (box->radius - distance) / box->radius;
    }
    return lbl_8034BF28;
}

/*
 * Casts a ray from point away from the box centre and returns the falloff
 * factor for the first box face it crosses, or 0 when point is not in front of
 * any face within bounds.
 */
f32 vertex_set_box_attenuation(const Vec3 *point, const Box *box)
{
    Plane ray;
    Vec3 hit;
    Plane *plane;
    const Vec3 *corner;
    s32 count;

    ray.point.x = point->x;
    ray.point.y = point->y;
    ray.point.z = point->z;
    plane = box_attenuation_face_planes;
    ray.normal.x = -((box->min.x + box->max.x) / 2.0f - point->x);
    ray.normal.y = -((box->min.y + box->max.y) / 2.0f - point->y);
    ray.normal.z = -((box->min.z + box->max.z) / 2.0f - point->z);
    corner = &box->min;
    count = 2;
    do {
        plane->point.x = corner->x;
        plane->point.y = corner->y;
        plane->point.z = corner->z;
        if (lbl_8034BF54 <= plane->normal.x * (point->x - corner->x) +
                plane->normal.z * (point->z - corner->z) &&
            lbl_8034BF28 == geometry_parallel_planes_distance(&ray, plane, &hit) &&
            box->min.y <= hit.y && box->max.y >= hit.y &&
            box->min.z <= hit.z && box->max.z >= hit.z) {
            return attenuation(point, hit.x, hit.y, hit.z, box);
        }

        plane[1].point.x = corner->x;
        plane[1].point.y = corner->y;
        plane[1].point.z = corner->z;
        if (lbl_8034BF54 <= plane[1].normal.x * (point->x - corner->x) +
                plane[1].normal.z * (point->z - corner->z) &&
            lbl_8034BF28 == geometry_parallel_planes_distance(&ray, &plane[1], &hit) &&
            box->min.y <= hit.y && box->max.y >= hit.y &&
            box->min.x <= hit.x && box->max.x >= hit.x) {
            return attenuation(point, hit.x, hit.y, hit.z, box);
        }
        plane += 2;
        corner++;
        count--;
    } while (count > 0);

    corner = &box->min;
    count = 2;
    do {
        plane->point.x = corner->x;
        plane->point.y = corner->y;
        plane->point.z = corner->z;
        if (lbl_8034BF54 <= plane->normal.y * (point->y - corner->y) &&
            lbl_8034BF28 == geometry_parallel_planes_distance(&ray, plane, &hit) &&
            box->min.x <= hit.x && box->max.x >= hit.x &&
            box->min.z <= hit.z && box->max.z >= hit.z) {
            return attenuation_y(point, hit.x, hit.y, hit.z, box);
        }
        plane++;
        corner++;
        count--;
    } while (count > 0);

    return lbl_8034BF28;
}
#pragma fp_contract reset

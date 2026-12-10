typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Triangle {
    Vec3 vertices[3];
} Triangle;

extern const f32 lbl_8034BC28;
extern void geometry_triangle_normal(const Triangle *triangle, Vec3 *normal);

#pragma fp_contract on
int triangle_plane_height_at(const Triangle *triangle, f32 *out_y, f32 x, f32 z) {
    Vec3 normal;
    f32 numerator;

    geometry_triangle_normal(triangle, &normal);
    if (lbl_8034BC28 != normal.y) {
        numerator = x - triangle->vertices[0].x;
        numerator = normal.x * numerator;
        numerator = normal.z * (z - triangle->vertices[0].z) + numerator;
        *out_y = triangle->vertices[0].y - numerator / normal.y;
        return 1;
    }
    return 0;
}

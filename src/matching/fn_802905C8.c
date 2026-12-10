typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Triangle {
    Vec3 vertices[3];
} Triangle;

void geometry_triangle_normal(const Triangle *triangle, Vec3 *normal) {
    const Vec3 *v0 = &triangle->vertices[0];
    const Vec3 *v1 = &triangle->vertices[1];
    const Vec3 *v2 = &triangle->vertices[2];

    normal->x = (v1->y - v0->y) * (v2->z - v0->z) -
                (v1->z - v0->z) * (v2->y - v0->y);
    normal->y = (v1->z - v0->z) * (v2->x - v0->x) -
                (v1->x - v0->x) * (v2->z - v0->z);
    normal->z = (v1->x - v0->x) * (v2->y - v0->y) -
                (v1->y - v0->y) * (v2->x - v0->x);
}

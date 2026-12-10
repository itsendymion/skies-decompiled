typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

/* Unnormalised triangle normal: (v1 - v0) x (v2 - v0). Same arithmetic as
   geometry_triangle_normal, which takes the three vertices as one Triangle. */
void geometry_three_point_normal(const Vec3 *v0, const Vec3 *v1, const Vec3 *v2, Vec3 *normal) {
    normal->x = (v1->y - v0->y) * (v2->z - v0->z) -
                (v1->z - v0->z) * (v2->y - v0->y);
    normal->y = (v1->z - v0->z) * (v2->x - v0->x) -
                (v1->x - v0->x) * (v2->z - v0->z);
    normal->z = (v1->x - v0->x) * (v2->y - v0->y) -
                (v1->y - v0->y) * (v2->x - v0->x);
}

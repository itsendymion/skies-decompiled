/* GC/1.3 default flags plus `-opt nopropagation`. */
typedef signed int s32;
typedef float f32;

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

/* Shared -0.001f area tolerance (.sdata2). */
extern const f32 lbl_8034BDB0;

/*
 * Oriented XZ point-in-triangle test. The vertices are translated by the
 * query point; the triangle is rejected when the signed area of an edge
 * (a,b), (b,c) or (c,a) falls below the negative tolerance. Each edge
 * u->v forms `uv = u.x * v.z` and `vu = v.x * u.z` and tests `vu - uv`.
 */
s32 triangle_contains_point_from_above(const Vec *query, const Vec *a, const Vec *b, const Vec *c)
{
    f32 bx;
    f32 bz;
    f32 ax;
    f32 az;
    f32 qx;
    f32 qz;
    f32 cx;
    f32 cz;
    f32 ab;
    f32 ba;
    f32 bc;
    f32 cb;
    f32 ca;
    f32 ac;

    qx = query->x;
    ax = a->x - qx;
    bx = b->x - qx;
    qz = query->z;
    bz = b->z - qz;
    az = a->z - qz;
    ab = ax * bz;
    ba = bx * az;
    if (lbl_8034BDB0 > ba - ab) {
        return 0;
    }

    cx = c->x - qx;
    cz = c->z - qz;
    bc = bx * cz;
    cb = cx * bz;
    if (lbl_8034BDB0 > cb - bc) {
        return 0;
    }

    ca = cx * az;
    ac = ax * cz;
    return !(lbl_8034BDB0 > ac - ca);
}

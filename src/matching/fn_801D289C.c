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
 * Oriented YZ point-in-triangle test. The vertices are translated by the
 * query point; the triangle is rejected when the signed area of an edge
 * (a,b), (b,c) or (c,a) falls below the negative tolerance. Each edge
 * u->v forms `uv = u.y * v.z` and `vu = v.y * u.z` and tests `vu - uv`.
 */
s32 triangle_contains_point_along_x(const Vec *query, const Vec *a, const Vec *b, const Vec *c)
{
    f32 by;
    f32 bz;
    f32 ay;
    f32 az;
    f32 qy;
    f32 qz;
    f32 cy;
    f32 cz;
    f32 ab;
    f32 ba;
    f32 bc;
    f32 cb;
    f32 ca;
    f32 ac;

    qy = query->y;
    ay = a->y - qy;
    by = b->y - qy;
    qz = query->z;
    bz = b->z - qz;
    az = a->z - qz;
    ab = ay * bz;
    ba = by * az;
    if (lbl_8034BDB0 > ba - ab) {
        return 0;
    }

    cy = c->y - qy;
    cz = c->z - qz;
    bc = by * cz;
    cb = cy * bz;
    if (lbl_8034BDB0 > cb - bc) {
        return 0;
    }

    ca = cy * az;
    ac = ay * cz;
    return !(lbl_8034BDB0 > ac - ca);
}

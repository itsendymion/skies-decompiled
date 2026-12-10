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
 * Oriented XY point-in-triangle test. The vertices are translated by the
 * query point; the triangle is rejected when the signed area of an edge
 * (a,b), (b,c) or (c,a) falls below the negative tolerance. Each edge
 * u->v forms `uv = u.x * v.y` and `vu = v.x * u.y` and tests `vu - uv`.
 */
s32 triangle_contains_point_along_z(const Vec *query, const Vec *a, const Vec *b, const Vec *c)
{
    f32 bx;
    f32 by;
    f32 ax;
    f32 ay;
    f32 qx;
    f32 qy;
    f32 cx;
    f32 cy;
    f32 ab;
    f32 ba;
    f32 bc;
    f32 cb;
    f32 ca;
    f32 ac;

    qx = query->x;
    ax = a->x - qx;
    bx = b->x - qx;
    qy = query->y;
    by = b->y - qy;
    ay = a->y - qy;
    ab = ax * by;
    ba = bx * ay;
    if (lbl_8034BDB0 > ba - ab) {
        return 0;
    }

    cx = c->x - qx;
    cy = c->y - qy;
    bc = bx * cy;
    cb = cx * by;
    if (lbl_8034BDB0 > cb - bc) {
        return 0;
    }

    ca = cx * ay;
    ac = ax * cy;
    return !(lbl_8034BDB0 > ac - ca);
}

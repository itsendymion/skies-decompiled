typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef f32 Mtx34[3][4];
typedef f32 (*MtxPtr)[4];

extern f32 render_reciprocal_sqrt(double value);
extern void material_multiply_matrix_onto(void *src, void *dst);

static inline f32 inverse_length(f32 x, f32 y, f32 z)
{
    f32 scale;

    scale = render_reciprocal_sqrt(x * x + y * y + z * z);
    return scale;
}

void render_camera_build_view_matrix(Vec3 *eye, Vec3 *target, Vec3 *up)
{
    Mtx34 view;
    MtxPtr m;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 bx;
    f32 by;
    f32 bz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 tz;
    f32 ty;
    f32 tx;
    f32 scale;
    f32 dot;

    m = view;
    ex = eye->x;
    ey = eye->y;
    ez = eye->z;
    bx = ex - target->x;
    by = ey - target->y;
    bz = ez - target->z;
    scale = inverse_length(bx, by, bz);
    bx *= scale;
    by *= scale;
    bz *= scale;

    ux = up->x;
    uy = up->y;
    uz = up->z;
    dot = ux * bx + uy * by + uz * bz;
    ux -= dot * bx;
    uy -= dot * by;
    uz -= dot * bz;
    scale = inverse_length(ux, uy, uz);
    ux *= scale;
    uy *= scale;
    uz *= scale;

    rx = uy * bz - uz * by;
    ry = uz * bx - ux * bz;
    rz = ux * by - uy * bx;
    tx = -rx * ex - ry * ey - rz * ez;
    ty = -ux * ex - uy * ey - uz * ez;
    tz = -bx * ex - by * ey - bz * ez;
    m[0][0] = rx;
    m[0][1] = ry;
    m[0][2] = rz;
    m[0][3] = tx;
    m[1][0] = ux;
    m[1][1] = uy;
    m[1][2] = uz;
    m[1][3] = ty;
    m[2][0] = bx;
    m[2][1] = by;
    m[2][2] = bz;
    m[2][3] = tz;
    material_multiply_matrix_onto(0, m);
}

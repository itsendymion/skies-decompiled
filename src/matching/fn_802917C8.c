/* Catmull-Rom interpolation of four Vec3 control points at parameter t. */
typedef float f32;
typedef struct Vec3 { f32 x, y, z; } Vec3;

void curve_catmull_rom(const Vec3 *points, Vec3 *out, Vec3 *unused, f32 t)
{
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 w0 = 0.5f * (-t3 + 2.0f * t2 - t);
    f32 w1 = 1.5f * t3 - 2.5f * t2 + 1.0f;
    f32 w2 = -1.5f * t3 + 2.0f * t2 + 0.5f * t;
    f32 w3 = 0.5f * (t3 - t2);

    out->x = w0 * points[0].x + w1 * points[1].x + w2 * points[2].x + w3 * points[3].x;
    out->y = w0 * points[0].y + w1 * points[1].y + w2 * points[2].y + w3 * points[3].y;
    out->z = w0 * points[0].z + w1 * points[1].z + w2 * points[2].z + w3 * points[3].z;
}

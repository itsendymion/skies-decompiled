typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

#include "fdlibm_compat.h"


#pragma fp_contract on

static inline f32 vec_length(const Vec3 *v)
{
    return fdlibm_sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void vec_normalize(const Vec3 *v, Vec3 *out)
{
    f32 length = vec_length(v);

    if (length != 0.0f) {
        out->x = v->x / length;
        out->y = v->y / length;
        out->z = v->z / length;
    } else {
        out->x = out->y = out->z = 0.0f;
    }
}

static inline void vec_scale_to(const Vec3 *dir, const Vec3 *ref, Vec3 *out)
{
    f32 length = vec_length(dir);

    if (length != 0.0f) {
        f32 scale = vec_length(ref) / length;

        out->x = dir->x * scale;
        out->y = dir->y * scale;
        out->z = dir->z * scale;
    } else {
        out->x = out->y = out->z = 0.0f;
    }
}

void bezier_handles_smooth(Vec3 *prev, Vec3 *point, Vec3 *next)
{
    Vec3 in_dir;
    Vec3 out_dir;
    Vec3 *in_view = &in_dir;
    Vec3 *out_view = &out_dir;
    Vec3 in_unit;
    Vec3 out_unit;
    Vec3 mid;

    {
        f32 px = point->x;
        f32 py = point->y;
        f32 pz = point->z;
        f32 qx = prev->x;
        f32 qy = prev->y;
        f32 qz = prev->z;

        in_dir.z = pz - qz;
        in_dir.y = py - qy;
        in_dir.x = px - qx;
    }
    {
        f32 nx = next->x;
        f32 ny = next->y;
        f32 nz = next->z;
        f32 px = point->x;
        f32 py = point->y;
        f32 pz = point->z;

        out_dir.z = nz - pz;
        out_dir.y = ny - py;
        out_dir.x = nx - px;
    }
    vec_normalize(in_view, &in_unit);
    vec_normalize(out_view, &out_unit);
    mid.x = 0.5f * (in_unit.x + out_unit.x);
    mid.y = 0.5f * (in_unit.y + out_unit.y);
    mid.z = 0.5f * (in_unit.z + out_unit.z);
    vec_scale_to(&mid, in_view, in_view);
    vec_scale_to(&mid, out_view, out_view);
    {
        f32 px = point->x;
        f32 py = point->y;
        f32 pz = point->z;
        f32 ix = in_view->x;
        f32 iy = in_view->y;
        f32 iz = in_view->z;

        prev->z = pz - iz;
        prev->y = py - iy;
        prev->x = px - ix;
    }
    {
        f32 px = point->x;
        f32 py = point->y;
        f32 pz = point->z;
        f32 ox = out_view->x;
        f32 oy = out_view->y;
        f32 oz = out_view->z;

        next->z = pz + oz;
        next->y = py + oy;
        next->x = px + ox;
    }
}

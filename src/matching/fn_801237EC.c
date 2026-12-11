#include "msl_sqrtf.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct ShipRopeTrailInitTrail {
    Vec3f points_000[50];
    Vec3f copies_258[50];
    Vec3f colors_4B0[50];
    Vec3f start_708;
    u8 pad_714[0x0C];
    Vec3f end_720;
    Vec3f origin_72C;
    f32 length_738;
    void *object_73C;
    void *object_740;
} ShipRopeTrailInitTrail;

typedef struct ShipRopeTrailInitController {
    u8 pad_00[0x20];
    u32 value_20;
} ShipRopeTrailInitController;

typedef struct ShipRopeTrailInitOwner {
    u8 pad_000[0x54];
    f32 length_54;
    u8 pad_058[0xA8];
    u32 value_100;
    u8 pad_104[0xC4];
    ShipRopeTrailInitController *controller_1C8;
    u8 pad_1CC[0x40];
    s32 id_20C;
    s32 id_210;
    u8 pad_214[0x48];
    ShipRopeTrailInitTrail *trail_25C;
} ShipRopeTrailInitOwner;


extern double __fabs(double value);
extern double fn_802622D8(double value); /* MSL cos */
extern double fn_80262840(double value); /* MSL sin */

static inline void copy_point(Vec3f *destination, const Vec3f *source)
{
    f32 z;
    f32 y;
    f32 x;

    x = source->x;
    y = source->y;
    z = source->z;

    destination->z = z;
    destination->y = y;
    destination->x = x;
}

static inline void add_point(Vec3f *destination, const Vec3f *a, const Vec3f *b)
{
    f32 bz;
    f32 by;
    f32 bx;
    f32 az;
    f32 ay;
    f32 ax;

    ax = a->x;
    ay = a->y;
    az = a->z;
    bx = b->x;
    by = b->y;
    bz = b->z;

    destination->z = az + bz;
    destination->y = ay + by;
    destination->x = ax + bx;
}

static inline void subtract_point(Vec3f *out, const Vec3f *a, const Vec3f *b)
{
    f32 bz;
    f32 by;
    f32 bx;
    f32 az;
    f32 ay;
    f32 ax;

    ax = a->x;
    ay = a->y;
    az = a->z;
    bx = b->x;
    by = b->y;
    bz = b->z;

    out->z = az - bz;
    out->y = ay - by;
    out->x = ax - bx;
}

static inline f32 vec_length(const Vec3f *v)
{
    double squared = __fabs(v->x * v->x + v->y * v->y + v->z * v->z);

    return sqrtf((f32)squared);
}

void ship_rope_trail_init(ShipRopeTrailInitOwner *owner)
{
    Vec3f *point;
    Vec3f *copy;
    Vec3f *color;
    ShipRopeTrailInitTrail *trail = owner->trail_25C;
    f32 angle = 0.0f;
    s32 i;
    Vec3f delta;
    Vec3f *delta_view = &delta;

    trail->object_740 = 0;
    trail->object_73C = 0;
    owner->id_20C = -1;
    owner->id_210 = -1;
    trail->origin_72C.x = 5.0f;
    trail->origin_72C.y = 15.0f;
    trail->origin_72C.z = 10.0f;
    copy_point(&trail->start_708, &trail->origin_72C);

    point = trail->points_000;
    copy = trail->copies_258;
    color = trail->colors_4B0;
    for (i = 0; i < 50; i++) {
        angle += 0.3926875f;
        point->x = 5.0 * fn_802622D8(angle);
        point->y = -10.0f;
        point->z = 5.0 * fn_80262840(angle);
        add_point(point, point, &trail->start_708);
        copy_point(copy, point);
        color->x = 0.0f;
        color->y = 0.0f;
        color->z = 0.0f;
        point++;
        copy++;
        color++;
    }

    copy_point(&trail->end_720, &trail->points_000[49]);
    subtract_point(delta_view, &trail->points_000[1], &trail->points_000[0]);
    trail->length_738 = vec_length(delta_view);
    owner->length_54 = trail->length_738;
    owner->value_100 = owner->controller_1C8->value_20;
}

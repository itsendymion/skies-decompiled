#include "msl_sqrtf.h"

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct ShipRopeTrailStepTrail {
    Vec3f points_000[50];
    Vec3f copies_258[50];
    Vec3f velocities_4B0[50];
    Vec3f start_708;
    u8 pad_714[0x0C];
    Vec3f end_720;
    u8 pad_72C[0x0C];
    f32 spacing_738;
    void *start_object_73C;
    void *end_object_740;
} ShipRopeTrailStepTrail;

typedef struct ShipRopeTrailStepSpec {
    u8 pad_00[0x24];
    u32 start_key_24;
    s32 start_mode_28;
    f32 start_offset_2C[3];
    u32 end_key_38;
    s32 end_mode_3C;
    f32 end_offset_40[3];
    f32 color_4C;
    f32 color_50;
    f32 color_54;
    f32 color_58;
    u8 pad_5C[0x0C];
} ShipRopeTrailStepSpec;

typedef struct ShipRopeTrailStepSubsystem {
    u8 pad_00[0x10];
    ShipRopeTrailStepSpec *spec_10;
} ShipRopeTrailStepSubsystem;

typedef struct ShipRopeTrailStepRoot {
    u8 pad_00[0x24];
    void *root_24;
} ShipRopeTrailStepRoot;

typedef struct ShipRopeTrailStepData {
    u8 pad_000[0x54];
    f32 spacing_54;
    u8 pad_058[0xA8];
    void *resource_100;
    u8 pad_104[0xC4];
    ShipRopeTrailStepSubsystem *subsystem_1C8;
    u8 pad_1CC[0x90];
    ShipRopeTrailStepTrail *trail_25C;
} ShipRopeTrailStepData;

extern double __fabs(double value);

extern ShipRopeTrailStepRoot *field_record_spawned_object(u32 key);
extern void *actor_script_target(void *root);
extern void *actor_node_pose_sample_at(void *object, s32 mode, f32 *first, s32 first_mode, f32 *second,
                         s32 *second_mode, u32 final_mode);
extern s32 render_texture_select_list(void *resource);
extern void render_texture_bind_current_list(s32 index);
extern void ship_draw_ribbon(ShipRopeTrailStepTrail *trail, s32 count, f32 red, f32 green, f32 blue, f32 alpha);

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

static inline void add_point(Vec3f *destination, const Vec3f *a,
                             const Vec3f *b)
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

static inline void subtract_point(Vec3f *out, const Vec3f *a,
                                  const Vec3f *b)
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

void ship_rope_trail_step(ShipRopeTrailStepData *data)
{
    ShipRopeTrailStepSpec *spec;
    ShipRopeTrailStepTrail *trail;
    Vec3f *copies;
    Vec3f *velocities;
    Vec3f *start;
    Vec3f *end;
    Vec3f *point;
    Vec3f *velocity;
    Vec3f *copy;
    Vec3f delta;
    Vec3f *delta_view = &delta;
    f32 x;
    f32 y;
    f32 z;
    f32 spacing;
    f32 length;
    f32 factor;
    s32 i;
    s32 k;

    trail = data->trail_25C;
    spec = data->subsystem_1C8->spec_10;
    spacing = data->spacing_54;
    copies = trail->copies_258;
    velocities = trail->velocities_4B0;
    start = &trail->start_708;
    trail->spacing_738 = spacing;
    end = &trail->end_720;
    trail->start_object_73C = actor_script_target(field_record_spawned_object(spec->start_key_24)->root_24);
    trail->end_object_740 = actor_script_target(field_record_spawned_object(spec->end_key_38)->root_24);
    actor_node_pose_sample_at(trail->start_object_73C, spec->start_mode_28, &start->x, 0, spec->start_offset_2C, 0, 1);
    actor_node_pose_sample_at(trail->end_object_740, spec->end_mode_3C, &end->x, 0, spec->end_offset_40, 0, 1);
    for (i = 0; i < 50; i++) {
        trail->points_000[i].y += -0.0049f;
    }
    point = trail->points_000;
    velocity = velocities;
    for (i = 0; i < 50; i++) {
        add_point(point, point, velocity);
        point++;
        velocity++;
    }
    for (k = 0; k < 10; k++) {
        copy_point(&copies[0], start);
        copy_point(&trail->points_000[0], start);
        copy_point(&copies[49], end);
        copy_point(&trail->points_000[49], end);
        for (i = 0; i < 49; i++) {
            Vec3f *next;

            point = &trail->points_000[i];
            next = &trail->points_000[i + 1];
            subtract_point(delta_view, next, point);
            length = vec_length(delta_view);
            factor = 0.2f * (spacing - length);
            factor /= length;
            x = delta_view->x * factor;
            y = delta_view->y * factor;
            z = delta_view->z * factor;
            point->x -= x;
            point->y -= y;
            point->z -= z;
            point[1].x += x;
            point[1].y += y;
            point[1].z += z;
        }
    }
    for (i = 0; i < 50; i++) {
        velocities[i].x = 0.96f * (trail->points_000[i].x - copies[i].x);
        velocities[i].y = 0.96f * (trail->points_000[i].y - copies[i].y);
        velocities[i].z = 0.96f * (trail->points_000[i].z - copies[i].z);
    }
    for (i = 0; i < 50; i++) {
        copy = &copies[i];
        point = &trail->points_000[i];
        copy_point(copy, point);
    }
    if (data->resource_100 != 0) {
        render_texture_select_list(data->resource_100);
        render_texture_bind_current_list(0);
    }
    ship_draw_ribbon(trail, 50, spec->color_4C, spec->color_50, spec->color_54, spec->color_58);
}

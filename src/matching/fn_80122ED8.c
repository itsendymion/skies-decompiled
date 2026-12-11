typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipRopeTrailResetVec3 {
    f32 x;
    f32 y;
    f32 z;
} ShipRopeTrailResetVec3;

typedef struct ShipRopeTrailResetTrail {
    ShipRopeTrailResetVec3 points_000[50];
    ShipRopeTrailResetVec3 copies_258[50];
    ShipRopeTrailResetVec3 colors_4B0[50];
    ShipRopeTrailResetVec3 start_708;
    u8 pad_714[0x0C];
    ShipRopeTrailResetVec3 end_720;
    u8 pad_72C[0x10];
    void *start_object_73C;
    void *end_object_740;
} ShipRopeTrailResetTrail;

typedef struct ShipRopeTrailResetSpec {
    u8 pad_00[0x28];
    s32 start_mode_28;
    f32 start_offset_2C[4];
    s32 end_mode_3C;
    f32 end_offset_40[4];
} ShipRopeTrailResetSpec;

typedef struct ShipRopeTrailResetSubsystem {
    u8 pad_00[0x10];
    ShipRopeTrailResetSpec *spec_10;
} ShipRopeTrailResetSubsystem;

typedef struct ShipRopeTrailResetData {
    u8 pad_000[0x1C8];
    ShipRopeTrailResetSubsystem *subsystem_1C8;
    u8 pad_1CC[0x90];
    ShipRopeTrailResetTrail *trail_25C;
} ShipRopeTrailResetData;

extern void *actor_node_pose_sample_at(void *object, s32 mode, f32 *first, s32 first_mode, f32 *second,
                         s32 *second_mode, u32 final_mode);

void ship_rope_trail_reset(ShipRopeTrailResetData *data)
{
    ShipRopeTrailResetSpec *spec;
    ShipRopeTrailResetTrail *trail;
    ShipRopeTrailResetVec3 *start;
    ShipRopeTrailResetVec3 *end;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 t;
    ShipRopeTrailResetVec3 *color;
    ShipRopeTrailResetVec3 *copy;
    ShipRopeTrailResetVec3 *point;
    s32 i;

    trail = data->trail_25C;
    spec = data->subsystem_1C8->spec_10;
    start = &trail->start_708;
    end = &trail->end_720;
    actor_node_pose_sample_at(trail->start_object_73C, spec->start_mode_28, &start->x, 0,
                spec->start_offset_2C, 0, 1);
    actor_node_pose_sample_at(trail->end_object_740, spec->end_mode_3C, &end->x, 0,
                spec->end_offset_40, 0, 1);
    dx = end->x - start->x;
    dy = end->y - start->y;
    dz = end->z - start->z;
    color = trail->colors_4B0;
    copy = trail->copies_258;
    point = trail->points_000;
    for (i = 0; i < 50; i++) {
        t = (f32)i / 50.0f;
        color->z = 0.0f;
        color->y = 0.0f;
        color->x = 0.0f;
        point->x = copy->x = start->x + dx * t;
        point->y = copy->y = start->y + dy * t;
        point->z = copy->z = start->z + dz * t;
        point++;
        copy++;
        color++;
    }
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct ShipCannonEffectRouteSetupState {
    u32 flags_00;
    u8 pad_04[4];
    s32 duration_08;
    u8 pad_0C[8];
    u16 id_14;
    u16 id_16;
    Vec3 vector_18;
    Vec3 aux_24;
    u8 pad_30[0x2C];
    void *node_5C;
    void *path_60;
    void *target_64;
    void *resource_68;
    void *resource_6C;
} ShipCannonEffectRouteSetupState;

typedef struct ShipCannonEffectRouteSetupPathRecord {
    u8 pad_00[0x10];
    s32 duration_10;
    u8 pad_14[8];
} ShipCannonEffectRouteSetupPathRecord;

typedef struct ShipCannonEffectRouteSetupRouteRoot {
    u8 pad_00[0x24];
    void *node_24;
} ShipCannonEffectRouteSetupRouteRoot;

typedef struct ShipCannonEffectRouteSetupRoute {
    u8 pad_00[0x10];
    ShipCannonEffectRouteSetupRouteRoot *root_10;
    ShipCannonEffectRouteSetupPathRecord records[1];
} ShipCannonEffectRouteSetupRoute;

typedef struct ShipCannonEffectRouteSetupNodeLink {
    u8 pad_00[0x10];
    void *object_10;
} ShipCannonEffectRouteSetupNodeLink;

typedef struct ShipCannonEffectRouteSetupNode {
    u8 pad_00[0x38];
    Vec3 position_38;
    u8 pad_44[0x136];
    u16 identifier_17A;
    u8 pad_17C[0x4C];
    ShipCannonEffectRouteSetupNodeLink *link_1C8;
} ShipCannonEffectRouteSetupNode;

typedef struct ShipCannonEffectRouteSetupOwner {
    u8 pad_00[0x38];
    Vec3 position_38;
    u8 pad_44[0x1A0];
    ShipCannonEffectRouteSetupRoute *route_1E4;
    u8 pad_1E8[5];
    s8 mode_1ED;
    s8 variant_1EE;
    u8 pad_1EF[1];
    s8 randomize_1F0;
    u8 pad_1F1[0x3B];
    u16 id_22C;
    u16 id_22E;
} ShipCannonEffectRouteSetupOwner;

extern void *actor_find_by_id(u32 id);
extern void script_request_queue_tag1(u16 id);
extern f32 points_distance_or_zero(const Vec3 *left, const Vec3 *right);
extern void ship_lane_sample_with_facing(void *state, s32 index, double duration);
extern s32 ship_entry_index_by_id(u16 id);
extern void point_difference(Vec3 *out, const Vec3 *left, const Vec3 *right);
extern void angle_pitch_and_yaw_of_vector(s32 rotation[3], const Vec3 *vector);
extern void ship_shot_tama00_place(ShipCannonEffectRouteSetupState *state, void *resource);
extern s32 game_rand(void);

extern const f32 lbl_8034A0B8;
extern const f32 lbl_8034A0D8;
extern const f32 lbl_8034A0DC;
extern const f32 lbl_8034A0E0;
extern const f32 lbl_8034A0E4;

void ship_cannon_effect_route_setup(ShipCannonEffectRouteSetupState *state, ShipCannonEffectRouteSetupOwner *owner) {
    ShipCannonEffectRouteSetupNode *node;
    ShipCannonEffectRouteSetupRoute *route;
    u16 id_low;
    s32 duration;
    s32 mode;
    s32 record_duration;
    Vec3 delta;
    u16 id_high;
    void *resource_low;
    void *resource_high;
    Vec3 *position;
    Vec3 *angles;
    f32 x;
    f32 y;
    f32 z;

    route = owner->route_1E4;
    if (route == 0) {
        return;
    }

    id_high = owner->id_22E;
    state->id_16 = id_high;
    resource_high = actor_find_by_id(id_high);
    state->resource_6C = resource_high;
    if (resource_high == 0) {
        return;
    }

    id_low = owner->id_22C;
    state->id_14 = id_low;
    resource_low = actor_find_by_id(id_low);
    state->resource_68 = resource_low;
    if (resource_low == 0) {
        return;
    }

    mode = owner->mode_1ED;
    if (mode != 0) {
        state->flags_00 |= 0x10200U;
    } else if (owner->variant_1EE != 0) {
        state->flags_00 |= 0x10000U;
    } else {
        script_request_queue_tag1(id_low);
    }

    if (owner->randomize_1F0 != 0) {
        state->flags_00 |= 0x20000U;
    }

    position = &owner->position_38;
    state->path_60 = &route->records[mode];
    node = route->root_10->node_24;
    state->node_5C = node;
    state->target_64 = (u8 *)node->link_1C8->object_10 + 0x3C;

    duration = (s32)(lbl_8034A0DC * points_distance_or_zero(&node->position_38,
                                                position) +
                     lbl_8034A0D8);
    if (duration > 0x32) {
        duration = 0x32;
    }
    record_duration = route->records[mode].duration_10;
    angles = &state->aux_24;
    state->duration_08 = duration;

    if (record_duration == 0) {
        if ((game_rand() & 1) != 0) {
            duration = (s32)((f32)duration +
                (lbl_8034A0E4 * (lbl_8034A0B8 * (f32)game_rand()) + lbl_8034A0E0));
        } else {
            duration = (s32)((f32)duration -
                (lbl_8034A0E4 * (lbl_8034A0B8 * (f32)game_rand()) + lbl_8034A0E0));
        }
    } else {
        state->flags_00 |= 0x100;
    }

    ship_lane_sample_with_facing(angles, ship_entry_index_by_id(node->identifier_17A),
                (f32)duration);
    point_difference(&delta, angles, position);
    angle_pitch_and_yaw_of_vector((s32 *)((u8 *)state->resource_68 + 0x44), &delta);
    ship_shot_tama00_place(state, state->resource_68);
    x = position->x;
    y = position->y;
    z = position->z;
    state->vector_18.z = z;
    state->vector_18.y = y;
    state->vector_18.x = x;
    state->flags_00 |= 1;
}

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteMarkerProximityLabelVec3 {
    f32 x;
    f32 y;
    f32 z;
} RouteMarkerProximityLabelVec3;

typedef struct RouteMarkerProximityLabelVectorPair {
    RouteMarkerProximityLabelVec3 position;
    RouteMarkerProximityLabelVec3 direction;
} RouteMarkerProximityLabelVectorPair;

/* 36-entry route table shared with marker_name_label_draw (label lookup). */
typedef struct RouteMarkerProximityLabelRouteEntry {
    u8 pad_00[0x08];
    s32 id_08;
    u32 flag_0C;
    f32 threshold_10;
} RouteMarkerProximityLabelRouteEntry;

typedef struct RouteMarkerProximityLabelRoute {
    u8 pad_00[0x38];
    RouteMarkerProximityLabelVec3 position_38;
    u8 pad_44[0x136];
    u16 id_17A;
    u8 pad_17C[0xDC];
    f32 alpha_258;
} RouteMarkerProximityLabelRoute;

/* Display state consumed by marker_label_place_and_fade / marker_name_label_draw. */
typedef struct RouteMarkerProximityLabelRouteState {
    s8 mode_00;
    u8 pad_01[0x07];
    s8 direction_08;
    u8 pad_09[0x03];
    f32 depth_0C;
    f32 fade_10;
} RouteMarkerProximityLabelRouteState;

typedef struct RouteMarkerProximityLabelFlagRow {
    u8 pad_00[0x08];
    u32 flags_08;
} RouteMarkerProximityLabelFlagRow;

extern RouteMarkerProximityLabelRouteEntry route_label_entries[];
extern RouteMarkerProximityLabelRouteState world_marker_label_state;
extern u32 event_flag_bits[];
extern RouteMarkerProximityLabelVectorPair camera_view;
extern RouteMarkerProximityLabelFlagRow *pad_record_table[];
extern f32 world_marker_label_radius;
extern s32 marker_label_shown;
extern s32 player_input_diverted;
extern s32 active_pad_index;
extern f32 lbl_803496C8;
extern f32 lbl_803496CC;

extern void vector_add_in_place(RouteMarkerProximityLabelVec3 *a, RouteMarkerProximityLabelVec3 *b);
extern f32 vector_length(RouteMarkerProximityLabelVec3 *vector);
extern s32 directions_within_35_degrees(RouteMarkerProximityLabelVectorPair *target, RouteMarkerProximityLabelRoute *route);
extern void script_entry_select_number(u16 id);
extern void marker_label_place_and_fade(RouteMarkerProximityLabelRouteState *state, RouteMarkerProximityLabelRoute *route);
extern void marker_name_label_draw(RouteMarkerProximityLabelRouteState *state, RouteMarkerProximityLabelRoute *route);

static inline s32 HasRouteEntry(s32 id)
{
    s32 i;

    for (i = 0; i < 36; i++) {
        if (id == route_label_entries[i].id_08) {
            return 1;
        }
    }
    return 0;
}

static inline f32 RouteThreshold(s32 id)
{
    s32 i;

    for (i = 0; i < 36; i++) {
        if (id == route_label_entries[i].id_08) {
            return route_label_entries[i].threshold_10;
        }
    }
    return lbl_803496CC;
}

static inline s32 FlagIsSet(u32 flag)
{
    s32 set = event_flag_bits[flag >> 5] & (1U << (flag & 31));
    set = set != 0;
    return set;
}

static inline s32 RouteFlagEnabled(s32 id)
{
    s32 i;

    for (i = 0; i < 36; i++) {
        if (id == route_label_entries[i].id_08) {
            if (FlagIsSet(route_label_entries[i].flag_0C)) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

static inline s32 IsWithinThreshold(RouteMarkerProximityLabelVec3 *target, RouteMarkerProximityLabelRoute *route)
{
    RouteMarkerProximityLabelVec3 delta;
    RouteMarkerProximityLabelVec3 point;

    delta.x = route->position_38.x;
    delta.y = route->position_38.y;
    delta.z = route->position_38.z;
    point.x = target->x;
    point.y = target->y;
    point.z = target->z;
    vector_add_in_place(&delta, &point);
    return vector_length(&delta) < world_marker_label_radius;
}

static inline s32 ActivateRoute(RouteMarkerProximityLabelRoute *route)
{
    RouteMarkerProximityLabelFlagRow *row = pad_record_table[active_pad_index];

    if ((row->flags_08 & 0x100) != 0 && player_input_diverted == 0) {
        script_entry_select_number(route->id_17A);
        player_input_diverted = 1;
        return 1;
    }
    return 0;
}

static inline s32 RouteIsActive(void)
{
    return marker_label_shown == 1 ? 1 : 0;
}

static inline void UpdateRouteDisplay(RouteMarkerProximityLabelRoute *route)
{
    RouteMarkerProximityLabelRouteState *state = &world_marker_label_state;

    marker_label_place_and_fade(state, route);
    if (!(lbl_803496CC >= route->alpha_258)) {
        if (RouteIsActive() != 1) {
            marker_label_shown = 1;
            event_flag_bits[34] |= 0x80;
            marker_name_label_draw(state, route);
        }
    }
}

s32 route_marker_proximity_label(RouteMarkerProximityLabelRoute *route)
{
    RouteMarkerProximityLabelVectorPair *target;
    s32 result;

    result = 0;
    if ((event_flag_bits[33] & 0x80000000) != 0) {
        return result;
    }

    if (!HasRouteEntry(route->id_17A)) {
        return result;
    }

    target = &camera_view;
    world_marker_label_radius = lbl_803496C8;
    world_marker_label_radius = RouteThreshold(route->id_17A);

    if (IsWithinThreshold(&target->position, route) == 0) {
        world_marker_label_state.direction_08 = -1;
        world_marker_label_state.mode_00 = 2;
    } else if (directions_within_35_degrees(target, route) == 0) {
        world_marker_label_state.direction_08 = -1;
        world_marker_label_state.mode_00 = 2;
    } else {
        world_marker_label_state.direction_08 = 1;
        world_marker_label_state.mode_00 = 1;
        result = ActivateRoute(route);
    }

    if (!RouteFlagEnabled(route->id_17A)) {
        return result;
    }

    UpdateRouteDisplay(route);
    return result;
}

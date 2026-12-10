typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f801EB01C {
    f32 x;
    f32 y;
    f32 z;
} Vec3f801EB01C;

typedef struct RouteRecord801EB01C {
    u8 pad_00[0x24];
    u32 count_24;
    u8 pad_28[8];
    u32 value_30;
} RouteRecord801EB01C;

typedef struct RouteController801EB01C {
    u8 pad_00[0x10];
    RouteRecord801EB01C *record_10;
} RouteController801EB01C;

typedef struct RouteState801EB01C {
    u8 pad_000[0x50];
    Vec3f801EB01C position_050;
    u8 pad_05c[0x108];
    f32 value_164;
    u8 pad_168[0xA];
    s16 state_172;
    u8 pad_174[0x10];
    s32 enabled_184;
    u8 pad_188[0x40];
    RouteController801EB01C *controller_1c8;
    u8 pad_1cc[0x66];
    u16 index_232;
    u8 pad_234[0x18];
    Vec3f801EB01C target_24c;
} RouteState801EB01C;

typedef struct CallbackSource801EB01C {
    u8 pad_00[0x18];
    u8 flags_18;
} CallbackSource801EB01C;

typedef struct CallbackTask801EB01C {
    u8 pad_00[8];
    CallbackSource801EB01C *source_08;
    u8 pad_0c[0xC];
    u8 flags_18;
    u8 pad_19[0xB];
    RouteState801EB01C *route_24;
} CallbackTask801EB01C;

typedef struct RouteGlobal801EB01C {
    u8 pad_00[0x38];
    Vec3f801EB01C position_38;
} RouteGlobal801EB01C;

typedef struct RouteDescriptor801EB01C {
    u32 field_00;
    s32 field_04;
    u32 field_08;
} RouteDescriptor801EB01C;

/*
 * Translation-unit statics at field_puzzle_statics (addressed through the .bss section base).
 * Only s_tint, s_descriptors and s_positions are used here; the Vec3s at +0xC..+0x3B belong
 * to field_puzzle_controller_task and other functions of the same retail unit.
 */
static f32 s_tint[3];
static Vec3f801EB01C s_camera_previous;
static Vec3f801EB01C s_camera_current;
static Vec3f801EB01C s_color_24;
static Vec3f801EB01C s_color_30;
static RouteDescriptor801EB01C s_descriptors[30];
static Vec3f801EB01C s_positions[30];
extern RouteGlobal801EB01C *player_actor;
extern s32 encounter_gate;
extern s32 field_puzzle_mode;
extern s32 field_puzzle_search_held;
extern s32 field_puzzle_alert_state;
extern s32 field_puzzle_marker_grown;
extern s32 field_puzzle_miss_timer;

extern f32 geometry_points_distance(Vec3f801EB01C *first, Vec3f801EB01C *second);
extern void field_puzzle_lead_motion_machine(RouteState801EB01C *route);
extern void actor_model_draw(RouteState801EB01C *route,
                        Vec3f801EB01C *position, s32 descriptor);
extern s32 field_puzzle_cursor_steer(RouteState801EB01C *route, f32 distance);
extern s32 route_parameter_count_at_least(RouteState801EB01C *route, u32 threshold);
extern void field_puzzle_target_path_step(RouteState801EB01C *route, s32 reached);

/*
 * Matching-only layout aid: GC/1.3.2 lays out .bss statics in first-use order, so this
 * accessor (dropped by the function selector) references them in retail order.
 */
void *fn_801EB01C_statics(s32 index)
{
    if (index == 0) {
        return s_tint;
    }
    if (index == 1) {
        return &s_camera_previous;
    }
    if (index == 2) {
        return &s_camera_current;
    }
    if (index == 3) {
        return &s_color_24;
    }
    if (index == 4) {
        return &s_color_30;
    }
    if (index == 5) {
        return s_descriptors;
    }
    return s_positions;
}

void field_puzzle_pointer_task(CallbackTask801EB01C *task)
{
    RouteState801EB01C *route;
    Vec3f801EB01C global_position;
    Vec3f801EB01C route_position;
    f32 distance;
    s32 reached;

    if ((task->source_08->flags_18 & 0x40) != 0) {
        task->flags_18 |= 0x40;
        return;
    }

    route = task->route_24;
    global_position.x = player_actor->position_38.x;
    global_position.y = player_actor->position_38.y;
    global_position.z = player_actor->position_38.z;
    route_position.x = route->target_24c.x;
    route_position.y = route->target_24c.y;
    route_position.z = route->target_24c.z;
    distance = geometry_points_distance(&global_position, &route_position);

    if (field_puzzle_marker_grown == 1) {
        if (distance < (f32)route->controller_1c8->record_10->count_24 ||
            field_puzzle_mode == 2) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s_tint[i] -= 0.1f;
                if (s_tint[i] < 0.0f) {
                    s_tint[i] = 0.0f;
                }
            }
        }
    }

    route->position_050.x = s_tint[0];
    route->position_050.y = s_tint[1];
    route->position_050.z = s_tint[2];
    route->enabled_184 = encounter_gate == 0;
    if (field_puzzle_search_held == 0) {
        route->enabled_184 = 1;
    }
    if (field_puzzle_mode != 0) {
        route->enabled_184 = 0;
    }

    field_puzzle_lead_motion_machine(route);
    actor_model_draw(route, &s_positions[route->index_232], s_descriptors[route->index_232].field_04);

    if (distance < (f32)route->controller_1c8->record_10->count_24) {
        field_puzzle_alert_state = field_puzzle_cursor_steer(route, distance);
    }
    if (field_puzzle_miss_timer != 0) {
        field_puzzle_alert_state = 0;
    }

    reached = 0;
    if (distance > (f32)route->controller_1c8->record_10->count_24) {
        reached = 1;
        if (route != 0) {
            f32 value;

            value = 0.0f;
            if (route_parameter_count_at_least(route, 0xF) != 0) {
                f32 raw = (f32)route->controller_1c8->record_10->value_30;

                value = raw *= 0.03f;
            }
            route->value_164 = value;
            route->state_172 = 0xB;
        }
    } else {
        if (route != 0) {
            f32 value;

            value = 0.0f;
            if (route_parameter_count_at_least(route, 0xF) != 0) {
                f32 raw = (f32)route->controller_1c8->record_10->value_30;

                value = raw *= 0.06f;
            }
            route->value_164 = value;
            route->state_172 = 0xC;
        }
    }
    field_puzzle_target_path_step(route, reached);
}

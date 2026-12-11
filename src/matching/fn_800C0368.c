typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct LightTrackPositionNowRouteKey {
    f32 x_00;
    f32 y_04;
    f32 z_08;
    u8 pad_0C[0x0C];
    u32 duration_18;
    f32 u_1C;
    f32 v_20;
} LightTrackPositionNowRouteKey;

typedef struct LightTrackPositionNowRoute {
    LightTrackPositionNowRouteKey keys_00[8];
} LightTrackPositionNowRoute;

typedef struct LightTrackPositionNowRuntime {
    u8 pad_0000[0xC8A];
    u16 key_counts_C8A[11];
    u32 remaining_CA0[227];
    LightTrackPositionNowRoute routes_102C[1];
} LightTrackPositionNowRuntime;

extern LightTrackPositionNowRuntime field_script_state;

#define ROUTE_KEY(route, index) field_script_state.routes_102C[route].keys_00[index]

static inline s32 fn_800C0368_next_key(s32 key, s32 count)
{
    if (key == count - 1) {
        return 1;
    }
    return (key + 1) % count;
}

void light_track_position_now(s32 route, f32 *position, f32 *extra)
{
    s32 count;
    s32 key;
    u32 remaining;
    s32 next;
    f32 t;

    remaining = field_script_state.remaining_CA0[route];
    for (key = 0; key < field_script_state.key_counts_C8A[route]; key++) {
        if (remaining <= ROUTE_KEY(route, key).duration_18) {
            break;
        }
        remaining -= ROUTE_KEY(route, key).duration_18;
    }
    count = field_script_state.key_counts_C8A[route];
    if (key == count) {
        key = 1;
    }
    next = fn_800C0368_next_key(key, count);
    t = (f32)(s32)remaining / (f32)ROUTE_KEY(route, key).duration_18;
    position[0] = t * (ROUTE_KEY(route, next).x_00 - ROUTE_KEY(route, key).x_00) + ROUTE_KEY(route, key).x_00;
    position[1] = t * (ROUTE_KEY(route, next).y_04 - ROUTE_KEY(route, key).y_04) + ROUTE_KEY(route, key).y_04;
    position[2] = t * (ROUTE_KEY(route, next).z_08 - ROUTE_KEY(route, key).z_08) + ROUTE_KEY(route, key).z_08;
    if (extra != 0) {
        extra[0] = t * (ROUTE_KEY(route, next).u_1C - ROUTE_KEY(route, key).u_1C) + ROUTE_KEY(route, key).u_1C;
        extra[1] = t * (ROUTE_KEY(route, next).v_20 - ROUTE_KEY(route, key).v_20) + ROUTE_KEY(route, key).v_20;
    }
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct RoutePickNextStateRouteState {
    u8 pad_00[0x28];
    u32 state_28;
    u8 pad_2C[0x04];
    u32 frames_30;
} RoutePickNextStateRouteState;

typedef struct RoutePickNextStateRouteController {
    u8 pad_00[0x10];
    RoutePickNextStateRouteState *state_10;
} RoutePickNextStateRouteController;

typedef struct RoutePickNextStateRouteObject {
    u8 pad_000[0x164];
    f32 value_164;
    u16 half_168;
    u8 pad_16A[0x06];
    u16 half_170;
    u16 half_172;
    u8 pad_174[0x54];
    RoutePickNextStateRouteController *controller_1C8;
} RoutePickNextStateRouteObject;

extern f32 lbl_80349A28;
extern f32 lbl_80349A54;

extern s32 route_parameter_count_at_least(RoutePickNextStateRouteObject *route, u32 threshold);

/* Picks the route's next state from its controller record mode (+0x28):
   0/default -> 2, 1..4 -> 3..6, 5/7 -> 7, 6/8 -> 8. Sets the rate +0x164
   and timer +0x172. Returns 10 without a valid record (npc_walker_task). */
s32 route_pick_next_state(RoutePickNextStateRouteObject *route) {
    s32 result = 10;

    if (route != 0) {
        /* The record's first word must be at least 14. */
        if (route_parameter_count_at_least(route, 14) != 0) {
            switch (route->controller_1C8->state_10->state_28) {
            case 0:
                if (route != 0) {
                    route->half_168 = 0;
                }
                result = 2;
                break;
            case 1:
                if (route != 0) {
                    route->half_168 = 0;
                }
                if (route != 0) {
                    f32 value = lbl_80349A28;

                    if (route_parameter_count_at_least(route, 14) != 0) {
                        value = lbl_80349A54 * (f32)route->controller_1C8->state_10->frames_30;
                    }
                    route->value_164 = value;
                    route->half_172 = 20;
                }
                result = 3;
                break;
            case 2:
                if (route != 0) {
                    route->half_168 = 0;
                }
                if (route != 0) {
                    f32 value = lbl_80349A28;

                    if (route_parameter_count_at_least(route, 14) != 0) {
                        value = lbl_80349A54 * (f32)route->controller_1C8->state_10->frames_30;
                    }
                    route->value_164 = value;
                    route->half_172 = 30;
                }
                result = 4;
                break;
            case 3:
                if (route != 0) {
                    route->half_168 = 0;
                }
                if (route != 0) {
                    f32 value = lbl_80349A28;

                    if (route_parameter_count_at_least(route, 14) != 0) {
                        value = lbl_80349A54 * (f32)route->controller_1C8->state_10->frames_30;
                    }
                    route->value_164 = value;
                    route->half_172 = 20;
                }
                result = 5;
                break;
            case 4:
                if (route != 0) {
                    route->half_168 = 0;
                }
                if (route != 0) {
                    f32 value = lbl_80349A28;

                    if (route_parameter_count_at_least(route, 14) != 0) {
                        value = lbl_80349A54 * (f32)route->controller_1C8->state_10->frames_30;
                    }
                    route->value_164 = value;
                    route->half_172 = 30;
                }
                result = 6;
                break;
            case 5:
            case 7:
                if (route != 0) {
                    route->half_168 = 0;
                }
                if (route != 0) {
                    f32 value = lbl_80349A28;

                    if (route_parameter_count_at_least(route, 14) != 0) {
                        value = lbl_80349A54 * (f32)route->controller_1C8->state_10->frames_30;
                    }
                    route->value_164 = value;
                    route->half_172 = 20;
                }
                result = 7;
                break;
            case 6:
            case 8:
                if (route != 0) {
                    route->half_168 = 0;
                }
                if (route != 0) {
                    f32 value = lbl_80349A28;

                    if (route_parameter_count_at_least(route, 14) != 0) {
                        value = lbl_80349A54 * (f32)route->controller_1C8->state_10->frames_30;
                    }
                    route->value_164 = value;
                    route->half_172 = 30;
                }
                result = 8;
                break;
            default:
                if (route != 0) {
                    route->half_168 = 0;
                }
                result = 2;
                break;
            }
        }
    }

    return result;
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct NpcWalkerStateFromModeRouteEntry {
    u8 pad_00[0x18];
    s16 value_18;
} NpcWalkerStateFromModeRouteEntry;

typedef struct NpcWalkerStateFromModeRouteState {
    u8 pad_00[0x28];
    u32 state_28;
    u8 pad_2C[0x04];
    u32 frames_30;
} NpcWalkerStateFromModeRouteState;

typedef struct NpcWalkerStateFromModeRouteController {
    u8 pad_00[0x10];
    NpcWalkerStateFromModeRouteState *state_10;
} NpcWalkerStateFromModeRouteController;

typedef struct NpcWalkerStateFromModeRouteObject {
    u8 pad_000[0x164];
    f32 value_164;
    s16 half_168;
    u8 pad_16A[0x08];
    u16 half_172;
    u8 pad_174[0x1C];
    f32 value_190;
    u8 pad_194[0x34];
    NpcWalkerStateFromModeRouteController *controller_1C8;
    u8 pad_1CC[0x0C];
    NpcWalkerStateFromModeRouteEntry *entry_1D8;
    u8 pad_1DC[0x40];
    u8 byte_21C;
    u8 pad_21D[0x37];
    f32 value_254;
} NpcWalkerStateFromModeRouteObject;

extern f32 lbl_80349A28;
extern f32 lbl_80349A48;
extern f32 lbl_80349A54;

extern void npc_walker_choose_next(NpcWalkerStateFromModeRouteObject *route);
extern s32 controller_table_nonempty(NpcWalkerStateFromModeRouteObject *route);
extern s32 route_parameter_count_at_least(NpcWalkerStateFromModeRouteObject *route, u32 threshold);

s32 npc_walker_state_from_mode(NpcWalkerStateFromModeRouteObject *route) {
    s32 ready;
    s32 result;

    result = 10;
    ready = 0;

    if (route != 0) {
        if (controller_table_nonempty(route) != 0) {
            if (route_parameter_count_at_least(route, 14) != 0) {
                ready = 1;
            }
        }
    }

    if (ready != 0) {
        s32 value;

        if (route->entry_1D8 != 0) {
            value = route->entry_1D8->value_18;
        } else {
            value = -1;
        }
        if (value >= 0) {
            if (route != 0) {
                route->byte_21C = value;
            }
        }

        switch (route->controller_1C8->state_10->state_28) {
        case 0:
            if (route != 0) {
                if (route->half_168 != 6) {
                    route->half_168 = 1;
                } else {
                    route->half_168 = 5;
                }
            }
            result = 2;
            break;
        case 1:
            npc_walker_choose_next(route);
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
            npc_walker_choose_next(route);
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
                if (route->half_168 == 9) {
                    route->value_190 = route->value_254;
                }
                route->half_168 = 7;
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
                if (route->half_168 == 9) {
                    route->value_190 = route->value_254;
                }
                route->half_168 = 7;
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
                if (route->half_168 == 9) {
                    route->value_190 = route->value_254;
                }
                route->half_168 = 7;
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
                if (route->half_168 == 9) {
                    route->value_190 = route->value_254;
                }
                route->half_168 = 7;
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

    return result;
}

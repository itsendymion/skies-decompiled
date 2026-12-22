typedef signed short s16;
typedef int s32;
typedef unsigned int u32;

typedef struct RouteEntry {
    u32 count;
    char pad_04[0x10];
    s32 mode;
} RouteEntry;

typedef struct RouteController {
    char pad_00[0x10];
    RouteEntry *entry_10;
} RouteController;

typedef struct RouteObject {
    char pad_00[0x1C8];
    RouteController *controller_1C8;
} RouteObject;

extern s16 route_condition_switch;

/*
 * Evaluates a route entry's condition mode (table word +0x14, requires a
 * count of at least 8): 0 and unknown modes pass, 1 requires route_condition_switch == 1,
 * 2 requires route_condition_switch == 0.
 */
s32 route_entry_condition_mode(RouteObject *route) {
    s32 valid;
    s32 result;
    RouteController *controller;
    RouteEntry *entry;

    result = 0;
    valid = 0;
    if (route != 0) {
        controller = route->controller_1C8;
        if (controller != 0) {
            entry = controller->entry_10;
            if (entry != 0 && entry->count >= 8) {
                valid = 1;
            }
        }
    }

    if (valid != 0) {
        entry = route->controller_1C8->entry_10;
        switch (entry->mode) {
            case 0:
                result = 1;
                break;
            case 1:
                if (route_condition_switch == 1) {
                    result = 1;
                }
                break;
            case 2:
                if (route_condition_switch == 0) {
                    result = 1;
                }
                break;
            default:
                result = 1;
                break;
        }
    }

    return result;
}

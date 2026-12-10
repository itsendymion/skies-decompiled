typedef int s32;
typedef unsigned int u32;

typedef struct CountRecord {
    u32 count;
} CountRecord;

typedef struct RouteController {
    char pad_00[0x10];
    CountRecord *record_10;
} RouteController;

typedef struct RouteObject {
    char pad_00[0x1C8];
    RouteController *controller_1C8;
} RouteObject;

/*
 * Returns 1 when the controller's +0x10 table count is at least `threshold`
 * (unsigned).
 */
s32 route_parameter_count_at_least(RouteObject *route, u32 threshold) {
    s32 result;
    RouteController *controller;
    CountRecord *record;

    result = 0;
    if (route != 0) {
        controller = route->controller_1C8;
        if (controller != 0) {
            record = controller->record_10;
            if (record != 0) {
                if (record->count >= threshold) {
                    result = 1;
                }
            }
        }
    }

    return result;
}

typedef int s32;
typedef unsigned int u32;

typedef struct ActiveRecord {
    u32 pad_00;
    u32 active;
} ActiveRecord;

typedef struct RouteController {
    char pad_00[0x20];
    ActiveRecord *record_20;
} RouteController;

typedef struct RouteObject {
    char pad_00[0x1C8];
    RouteController *controller_1C8;
} RouteObject;

/*
 * Returns 1 when the controller's +0x20 record exists and its word +0x04 is
 * nonzero.
 */
s32 route_controller_record20_active(RouteObject *route) {
    s32 result;
    RouteController *controller;
    ActiveRecord *record;

    result = 0;
    if (route != 0) {
        controller = route->controller_1C8;
        if (controller != 0) {
            record = controller->record_20;
            if (record != 0) {
                if (record->active != 0) {
                    result = 1;
                }
            }
        }
    }

    return result;
}

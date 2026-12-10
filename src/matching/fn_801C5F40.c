typedef int s32;
typedef unsigned int u32;

typedef struct CountRecord {
    u32 count;
} CountRecord;

typedef struct RouteController {
    char pad_00[0x1C];
    CountRecord *record_1C;
} RouteController;

typedef struct RouteObject {
    char pad_00[0x1C8];
    RouteController *controller_1C8;
} RouteObject;

/*
 * Returns 1 when `value` indexes the controller's +0x1C table (count nonzero
 * and greater than value).
 */
s32 controller_table_has_index(RouteObject *route, u32 value) {
    s32 result;
    RouteController *controller;
    CountRecord *record;
    u32 count;

    result = 0;
    if (route != 0) {
        controller = route->controller_1C8;
        if (controller != 0) {
            record = controller->record_1C;
            if (record != 0) {
                count = record->count;
                if (count != 0 && count > value) {
                    result = 1;
                }
            }
        }
    }

    return result;
}

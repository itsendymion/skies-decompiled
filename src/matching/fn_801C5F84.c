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

/* Returns 1 when the controller's +0x1C table exists and is non-empty. */
s32 controller_table_nonempty(RouteObject *route) {
    s32 result;
    RouteController *controller;
    CountRecord *record;

    result = 0;
    if (route != 0) {
        controller = route->controller_1C8;
        if (controller != 0) {
            record = controller->record_1C;
            if (record != 0) {
                if (record->count != 0) {
                    result = 1;
                }
            }
        }
    }

    return result;
}

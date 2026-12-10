typedef int s32;
typedef unsigned int u32;

typedef struct ActiveRecord {
    u32 pad_00;
    u32 active;
} ActiveRecord;

typedef struct RouteObject {
    char pad_00[0x100];
    ActiveRecord *record_100;
} RouteObject;

/*
 * Returns 1 when the route's +0x100 record exists and its word +0x04 is
 * nonzero.
 */
s32 route_record100_active(RouteObject *route) {
    s32 result;
    ActiveRecord *record;

    result = 0;
    if (route != 0) {
        record = route->record_100;
        if (record != 0) {
            if (record->active != 0) {
                result = 1;
            }
        }
    }

    return result;
}

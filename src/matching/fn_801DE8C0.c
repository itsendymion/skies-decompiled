typedef signed int s32;
typedef float f32;

typedef struct RoutePathPlaceObjectsRouteEntry {
    f32 position[3];
    f32 position_step[3];
    f32 rotation[3];
    f32 rotation_step[3];
    f32 scale[4];
    f32 scale_step[4];
} RoutePathPlaceObjectsRouteEntry;

typedef struct RoutePathPlaceObjectsRoutePath {
    RoutePathPlaceObjectsRouteEntry *entries;
    s32 count;
} RoutePathPlaceObjectsRoutePath;

typedef struct RoutePathPlaceObjectsRouteObject {
    char pad_000[0x1C];
    f32 position[4];
    char pad_02C[0x24];
    f32 rotation[3];
    char pad_05C[0x58];
    f32 scale[3];
} RoutePathPlaceObjectsRouteObject;

extern void route_object_draw_plain_wrapped(RoutePathPlaceObjectsRouteObject *route);

void route_path_place_objects(RoutePathPlaceObjectsRouteObject *route, RoutePathPlaceObjectsRoutePath *path) {
    RoutePathPlaceObjectsRouteEntry *entry;
    s32 count;

    entry = path->entries;
    if ((count = path->count) > 0) {
        do {
            route->scale[0] = entry->position[0] + entry->position_step[0];
            route->scale[1] = entry->position[1] + entry->position_step[1];
            route->scale[2] = entry->position[2] + entry->position_step[2];
            route->rotation[0] = entry->rotation[0] + entry->rotation_step[0];
            route->rotation[1] = entry->rotation[1] + entry->rotation_step[1];
            route->rotation[2] = entry->rotation[2] + entry->rotation_step[2];
            route->position[0] = entry->scale[0] + entry->scale_step[0];
            route->position[1] = entry->scale[1] + entry->scale_step[1];
            route->position[2] = entry->scale[2] + entry->scale_step[2];
            route->position[3] = entry->scale[3] + entry->scale_step[3];
            route_object_draw_plain_wrapped(route);
            entry++;
        } while (--count > 0);
    }
}

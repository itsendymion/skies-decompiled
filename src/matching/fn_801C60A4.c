typedef int s32;

typedef struct RouteController RouteController;

typedef struct RouteObject {
    char pad_00[0x1C8];
    RouteController *controller_1C8;
} RouteObject;

/* Returns 1 when the route is non-null and has a controller at +0x1C8. */
s32 route_has_controller(RouteObject *route) {
    s32 result;

    result = 0;
    if (route != 0) {
        if (route->controller_1C8 != 0) {
            result = 1;
        }
    }

    return result;
}

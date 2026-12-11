typedef struct RouteObjectDrawByStateRouteObject {
    char pad_000[0x19C];
    int field_19C;
} RouteObjectDrawByStateRouteObject;

extern void route_object_draw_blended(RouteObjectDrawByStateRouteObject *route);
extern void route_object_draw_with_textures(RouteObjectDrawByStateRouteObject *route);

void route_object_draw_by_state(RouteObjectDrawByStateRouteObject *route) {
    if (route != 0) {
        if (route->field_19C != 0) {
            route_object_draw_with_textures(route);
        } else {
            route_object_draw_blended(route);
        }
    }
}

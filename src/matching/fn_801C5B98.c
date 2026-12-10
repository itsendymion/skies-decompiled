typedef struct RouteObject801C5B98 {
    char pad_000[0x19C];
    int field_19C;
} RouteObject801C5B98;

extern void route_object_draw_blended(RouteObject801C5B98 *route);
extern void route_object_draw_with_textures(RouteObject801C5B98 *route);

void route_object_draw_by_state(RouteObject801C5B98 *route) {
    if (route != 0) {
        if (route->field_19C != 0) {
            route_object_draw_with_textures(route);
        } else {
            route_object_draw_blended(route);
        }
    }
}

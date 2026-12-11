typedef struct RouteObjectDrawPlainWrappedRouteObject {
    char pad_000[0x198];
    int field_198;
} RouteObjectDrawPlainWrappedRouteObject;

extern void route_object_draw_three_ways(int mode, RouteObjectDrawPlainWrappedRouteObject* route);

void route_object_draw_plain_wrapped(RouteObjectDrawPlainWrappedRouteObject* route) {
    route_object_draw_three_ways(0, route);
    route->field_198 = 1;
}

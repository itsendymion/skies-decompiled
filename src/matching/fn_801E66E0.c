typedef struct RouteObject801E66E0 {
    char pad_000[0x198];
    int field_198;
} RouteObject801E66E0;

extern void route_object_draw_three_ways(int mode, RouteObject801E66E0* route);

void route_object_draw_plain_wrapped(RouteObject801E66E0* route) {
    route_object_draw_three_ways(0, route);
    route->field_198 = 1;
}

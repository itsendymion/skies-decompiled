extern void route_object_draw_three_ways(int mode, void *route);

void route_object_draw_deferred_fog(void *route) {
    route_object_draw_three_ways(1, route);
}

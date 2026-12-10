extern void route_object_draw_three_ways(int mode, void *route);

void route_object_draw_deferred_state(void *route) {
    route_object_draw_three_ways(2, route);
}

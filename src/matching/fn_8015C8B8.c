typedef struct RouteState8015C8B8 {
    char pad_000[0x260];
    void *route_260;
} RouteState8015C8B8;

typedef struct RouteOwner8015C8B8 {
    char pad_000[0x1D8];
    RouteState8015C8B8 *state_1D8;
} RouteOwner8015C8B8;

extern void *ship_route_pointers[6];

void ship_route_select_pointer(RouteOwner8015C8B8 *owner, int route_id) {
    RouteState8015C8B8 *state = owner->state_1D8;
    void *route;

    if (state == 0) {
        return;
    }
    if (route_id >= 6) {
        return;
    }

    if (route_id < 0) {
        route = 0;
    } else {
        route = ship_route_pointers[route_id];
    }
    state->route_260 = route;
}

typedef struct ShipRouteSelectPointerRouteState {
    char pad_000[0x260];
    void *route_260;
} ShipRouteSelectPointerRouteState;

typedef struct ShipRouteSelectPointerRouteOwner {
    char pad_000[0x1D8];
    ShipRouteSelectPointerRouteState *state_1D8;
} ShipRouteSelectPointerRouteOwner;

extern void *ship_route_pointers[6];

void ship_route_select_pointer(ShipRouteSelectPointerRouteOwner *owner, int route_id) {
    ShipRouteSelectPointerRouteState *state = owner->state_1D8;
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

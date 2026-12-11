typedef struct ShipRouteObjectUpdateBNested {
    char pad_00[8];
    void* object_08;
} ShipRouteObjectUpdateBNested;

typedef struct ShipRouteObjectUpdateBOwner {
    char pad_000[0x1D8];
    ShipRouteObjectUpdateBNested* nested_1D8;
} ShipRouteObjectUpdateBOwner;

extern void route_update_simple_draw_and_animate(void* object);

int ship_route_object_update_b(ShipRouteObjectUpdateBOwner* owner) {
    if (owner != 0 && owner->nested_1D8 != 0 &&
        owner->nested_1D8->object_08 != 0) {
        route_update_simple_draw_and_animate(owner->nested_1D8->object_08);
        return 1;
    }
    return 0;
}

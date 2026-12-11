typedef struct ShipRouteObjectUpdateCNested {
    char pad_00[8];
    void* object_08;
} ShipRouteObjectUpdateCNested;

typedef struct ShipRouteObjectUpdateCOwner {
    char pad_000[0x1D8];
    ShipRouteObjectUpdateCNested* nested_1D8;
} ShipRouteObjectUpdateCOwner;

extern void route_object_draw_plain_wrapped(void* object);

int ship_route_object_update_c(ShipRouteObjectUpdateCOwner* owner) {
    if (owner != 0 && owner->nested_1D8 != 0 &&
        owner->nested_1D8->object_08 != 0) {
        route_object_draw_plain_wrapped(owner->nested_1D8->object_08);
        return 1;
    }
    return 0;
}

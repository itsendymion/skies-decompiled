typedef struct ShipRouteObjectUpdateANested {
    char pad_00[8];
    void* object_08;
} ShipRouteObjectUpdateANested;

typedef struct ShipRouteObjectUpdateAOwner {
    char pad_000[0x1D8];
    ShipRouteObjectUpdateANested* nested_1D8;
} ShipRouteObjectUpdateAOwner;

extern void route_object_draw_with_textures(void* object);

int ship_route_object_update_a(ShipRouteObjectUpdateAOwner* owner) {
    if (owner != 0 && owner->nested_1D8 != 0 &&
        owner->nested_1D8->object_08 != 0) {
        route_object_draw_with_textures(owner->nested_1D8->object_08);
        return 1;
    }
    return 0;
}

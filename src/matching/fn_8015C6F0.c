typedef struct ShipRouteObjectSubmitNested {
    char pad_00[8];
    void* object_08;
} ShipRouteObjectSubmitNested;

typedef struct ShipRouteObjectSubmitOwner {
    char pad_000[0x1D8];
    ShipRouteObjectSubmitNested* nested_1D8;
} ShipRouteObjectSubmitOwner;

extern void actor_apply_animation_offset(void* object);

int ship_route_object_submit(ShipRouteObjectSubmitOwner* owner) {
    if (owner != 0 && owner->nested_1D8 != 0 &&
        owner->nested_1D8->object_08 != 0) {
        actor_apply_animation_offset(owner->nested_1D8->object_08);
        return 1;
    }
    return 0;
}

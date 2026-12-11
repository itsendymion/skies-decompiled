typedef struct ShipRouteAnimationStartSecondNested {
    char pad_00[8];
    void* object_08;
} ShipRouteAnimationStartSecondNested;

typedef struct ShipRouteAnimationStartSecondOwner {
    char pad_000[0x1D8];
    ShipRouteAnimationStartSecondNested* nested_1D8;
} ShipRouteAnimationStartSecondOwner;

extern void route_update_detailed_draw_and_advance(void* object);

int ship_route_animation_start_second(ShipRouteAnimationStartSecondOwner* owner) {
    if (owner != 0 && owner->nested_1D8 != 0 &&
        owner->nested_1D8->object_08 != 0) {
        route_update_detailed_draw_and_advance(owner->nested_1D8->object_08);
        return 1;
    }
    return 0;
}

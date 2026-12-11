typedef struct ShipRouteAnimationStartFirstNested {
    char pad_00[8];
    void* object_08;
} ShipRouteAnimationStartFirstNested;

typedef struct ShipRouteAnimationStartFirstOwner {
    char pad_000[0x1D8];
    ShipRouteAnimationStartFirstNested* nested_1D8;
} ShipRouteAnimationStartFirstOwner;

extern void route_update_detailed_draw_and_animate(void* object);

int ship_route_animation_start_first(ShipRouteAnimationStartFirstOwner* owner) {
    if (owner != 0 && owner->nested_1D8 != 0 &&
        owner->nested_1D8->object_08 != 0) {
        route_update_detailed_draw_and_animate(owner->nested_1D8->object_08);
        return 1;
    }
    return 0;
}

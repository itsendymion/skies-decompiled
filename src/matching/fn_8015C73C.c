typedef struct Nested8015C73C {
    char pad_00[8];
    void* object_08;
} Nested8015C73C;

typedef struct Owner8015C73C {
    char pad_000[0x1D8];
    Nested8015C73C* nested_1D8;
} Owner8015C73C;

extern void route_update_detailed_draw_and_animate(void* object);

int ship_route_animation_start_first(Owner8015C73C* owner) {
    if (owner != 0 && owner->nested_1D8 != 0 &&
        owner->nested_1D8->object_08 != 0) {
        route_update_detailed_draw_and_animate(owner->nested_1D8->object_08);
        return 1;
    }
    return 0;
}

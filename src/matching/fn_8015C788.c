typedef struct Nested8015C788 {
    char pad_00[8];
    void* object_08;
} Nested8015C788;

typedef struct Owner8015C788 {
    char pad_000[0x1D8];
    Nested8015C788* nested_1D8;
} Owner8015C788;

extern void route_update_detailed_draw_and_advance(void* object);

int ship_route_animation_start_second(Owner8015C788* owner) {
    if (owner != 0 && owner->nested_1D8 != 0 &&
        owner->nested_1D8->object_08 != 0) {
        route_update_detailed_draw_and_advance(owner->nested_1D8->object_08);
        return 1;
    }
    return 0;
}

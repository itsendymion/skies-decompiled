typedef struct Nested8015C820 {
    char pad_00[8];
    void* object_08;
} Nested8015C820;

typedef struct Owner8015C820 {
    char pad_000[0x1D8];
    Nested8015C820* nested_1D8;
} Owner8015C820;

extern void route_update_simple_draw_and_animate(void* object);

int ship_route_object_update_b(Owner8015C820* owner) {
    if (owner != 0 && owner->nested_1D8 != 0 &&
        owner->nested_1D8->object_08 != 0) {
        route_update_simple_draw_and_animate(owner->nested_1D8->object_08);
        return 1;
    }
    return 0;
}

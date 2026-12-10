typedef struct Nested8015C86C {
    char pad_00[8];
    void* object_08;
} Nested8015C86C;

typedef struct Owner8015C86C {
    char pad_000[0x1D8];
    Nested8015C86C* nested_1D8;
} Owner8015C86C;

extern void route_object_draw_plain_wrapped(void* object);

int ship_route_object_update_c(Owner8015C86C* owner) {
    if (owner != 0 && owner->nested_1D8 != 0 &&
        owner->nested_1D8->object_08 != 0) {
        route_object_draw_plain_wrapped(owner->nested_1D8->object_08);
        return 1;
    }
    return 0;
}

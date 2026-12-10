typedef struct Nested8015C7D4 {
    char pad_00[8];
    void* object_08;
} Nested8015C7D4;

typedef struct Owner8015C7D4 {
    char pad_000[0x1D8];
    Nested8015C7D4* nested_1D8;
} Owner8015C7D4;

extern void route_object_draw_with_textures(void* object);

int ship_route_object_update_a(Owner8015C7D4* owner) {
    if (owner != 0 && owner->nested_1D8 != 0 &&
        owner->nested_1D8->object_08 != 0) {
        route_object_draw_with_textures(owner->nested_1D8->object_08);
        return 1;
    }
    return 0;
}

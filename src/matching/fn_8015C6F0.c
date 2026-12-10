typedef struct Nested8015C6F0 {
    char pad_00[8];
    void* object_08;
} Nested8015C6F0;

typedef struct Owner8015C6F0 {
    char pad_000[0x1D8];
    Nested8015C6F0* nested_1D8;
} Owner8015C6F0;

extern void actor_apply_animation_offset(void* object);

int ship_route_object_submit(Owner8015C6F0* owner) {
    if (owner != 0 && owner->nested_1D8 != 0 &&
        owner->nested_1D8->object_08 != 0) {
        actor_apply_animation_offset(owner->nested_1D8->object_08);
        return 1;
    }
    return 0;
}

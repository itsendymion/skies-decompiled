typedef struct Fn801A6824Inner {
    char pad_00[0x204];
    void *resource_204;
} Fn801A6824Inner;

typedef struct Fn801A6824Owner {
    char pad_00[0x24];
    Fn801A6824Inner *inner_24;
} Fn801A6824Owner;

extern void arena_free_list0_clone(void *resource);

void card_menu_free_location_file(Fn801A6824Owner *owner) {
    void *resource = owner->inner_24->resource_204;

    if (resource != 0) {
        arena_free_list0_clone(resource);
        owner->inner_24->resource_204 = 0;
    }
}

typedef struct CardMenuFreeLocationFileInner {
    char pad_00[0x204];
    void *resource_204;
} CardMenuFreeLocationFileInner;

typedef struct CardMenuFreeLocationFileOwner {
    char pad_00[0x24];
    CardMenuFreeLocationFileInner *inner_24;
} CardMenuFreeLocationFileOwner;

extern void arena_free_list0_clone(void *resource);

void card_menu_free_location_file(CardMenuFreeLocationFileOwner *owner) {
    void *resource = owner->inner_24->resource_204;

    if (resource != 0) {
        arena_free_list0_clone(resource);
        owner->inner_24->resource_204 = 0;
    }
}

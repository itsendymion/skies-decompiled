typedef unsigned short u16;

typedef struct CardMenuLoadLocationFileInner {
    char pad_00[0x10];
    u16 value_10;
    char pad_12[0x1F2];
    void *resource_204;
} CardMenuLoadLocationFileInner;

typedef struct CardMenuLoadLocationFileOwner {
    char pad_00[0x24];
    CardMenuLoadLocationFileInner *inner_24;
} CardMenuLoadLocationFileOwner;

extern char card_menu_load_location_file_path[];
extern void *file_load_whole(void *descriptor);
extern int worldmap_region_code_at_player(void *resource);

void card_menu_load_location_file(CardMenuLoadLocationFileOwner *owner) {
    owner->inner_24->resource_204 = file_load_whole(card_menu_load_location_file_path);
    if (owner->inner_24->resource_204 != 0) {
        owner->inner_24->value_10 = worldmap_region_code_at_player(owner->inner_24->resource_204);
    }
}

typedef unsigned short u16;

typedef struct Fn801A686CInner {
    char pad_00[0x10];
    u16 value_10;
    char pad_12[0x1F2];
    void *resource_204;
} Fn801A686CInner;

typedef struct Fn801A686COwner {
    char pad_00[0x24];
    Fn801A686CInner *inner_24;
} Fn801A686COwner;

extern char lbl_802B69C0[];
extern void *file_load_whole(void *descriptor);
extern int worldmap_region_code_at_player(void *resource);

void card_menu_load_location_file(Fn801A686COwner *owner) {
    owner->inner_24->resource_204 = file_load_whole(lbl_802B69C0);
    if (owner->inner_24->resource_204 != 0) {
        owner->inner_24->value_10 = worldmap_region_code_at_player(owner->inner_24->resource_204);
    }
}

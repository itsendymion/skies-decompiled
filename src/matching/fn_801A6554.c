typedef struct Fn801A6554Resource {
    char pad_00[0x28];
    void *inner_28;
} Fn801A6554Resource;

typedef struct Fn801A6554Inner {
    char pad_00[0x20C];
    Fn801A6554Resource *slots_20C[16];
} Fn801A6554Inner;

typedef struct Fn801A6554Owner {
    char pad_00[0x24];
    Fn801A6554Inner *inner_24;
} Fn801A6554Owner;

extern int panel_record_is_animating(void *inner);

int card_menu_any_display_animating(Fn801A6554Owner *owner) {
    int offset;
    int index;

    for (offset = 0, index = 0; index < 16; offset += 4, index++) {
        Fn801A6554Resource *resource = *(Fn801A6554Resource **)(
            (char *)owner->inner_24 + 0x20C + offset);

        if (resource != 0 && panel_record_is_animating(resource->inner_28) != 0) {
            return 1;
        }
    }
    return 0;
}

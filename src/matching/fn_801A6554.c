typedef struct CardMenuAnyDisplayAnimatingResource {
    char pad_00[0x28];
    void *inner_28;
} CardMenuAnyDisplayAnimatingResource;

typedef struct CardMenuAnyDisplayAnimatingInner {
    char pad_00[0x20C];
    CardMenuAnyDisplayAnimatingResource *slots_20C[16];
} CardMenuAnyDisplayAnimatingInner;

typedef struct CardMenuAnyDisplayAnimatingOwner {
    char pad_00[0x24];
    CardMenuAnyDisplayAnimatingInner *inner_24;
} CardMenuAnyDisplayAnimatingOwner;

extern int panel_record_is_animating(void *inner);

int card_menu_any_display_animating(CardMenuAnyDisplayAnimatingOwner *owner) {
    int offset;
    int index;

    for (offset = 0, index = 0; index < 16; offset += 4, index++) {
        CardMenuAnyDisplayAnimatingResource *resource = *(CardMenuAnyDisplayAnimatingResource **)(
            (char *)owner->inner_24 + 0x20C + offset);

        if (resource != 0 && panel_record_is_animating(resource->inner_28) != 0) {
            return 1;
        }
    }
    return 0;
}

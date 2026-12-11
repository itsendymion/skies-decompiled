typedef struct CardMenuFinishAnimationsResource {
    char pad_00[0x28];
    void *inner_28;
} CardMenuFinishAnimationsResource;

typedef struct CardMenuFinishAnimationsInner {
    char pad_00[0x20C];
    CardMenuFinishAnimationsResource *slots_20C[16];
} CardMenuFinishAnimationsInner;

typedef struct CardMenuFinishAnimationsOwner {
    char pad_00[0x24];
    CardMenuFinishAnimationsInner *inner_24;
} CardMenuFinishAnimationsOwner;

extern void panel_record_finish_animation(void *inner);

void card_menu_finish_animations(CardMenuFinishAnimationsOwner *owner) {
    int offset;
    int index;

    for (offset = 0, index = 0; index < 16; offset += 4, index++) {
        CardMenuFinishAnimationsResource *resource = *(CardMenuFinishAnimationsResource **)(
            (char *)owner->inner_24 + 0x20C + offset);

        if (resource != 0 && resource->inner_28 != 0) {
            panel_record_finish_animation(resource->inner_28);
        }
    }
}

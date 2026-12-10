typedef struct Fn801A64E0Resource {
    char pad_00[0x28];
    void *inner_28;
} Fn801A64E0Resource;

typedef struct Fn801A64E0Inner {
    char pad_00[0x20C];
    Fn801A64E0Resource *slots_20C[16];
} Fn801A64E0Inner;

typedef struct Fn801A64E0Owner {
    char pad_00[0x24];
    Fn801A64E0Inner *inner_24;
} Fn801A64E0Owner;

extern void panel_record_finish_animation(void *inner);

void card_menu_finish_animations(Fn801A64E0Owner *owner) {
    int offset;
    int index;

    for (offset = 0, index = 0; index < 16; offset += 4, index++) {
        Fn801A64E0Resource *resource = *(Fn801A64E0Resource **)(
            (char *)owner->inner_24 + 0x20C + offset);

        if (resource != 0 && resource->inner_28 != 0) {
            panel_record_finish_animation(resource->inner_28);
        }
    }
}

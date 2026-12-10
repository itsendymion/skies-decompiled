typedef struct Fn801A65D4Inner {
    char pad_00[0x20C];
    void *slots_20C[16];
} Fn801A65D4Inner;

typedef struct Fn801A65D4Owner {
    char pad_00[0x24];
    Fn801A65D4Inner *inner_24;
} Fn801A65D4Owner;

extern void task_release(void *resource);

void card_menu_close_displays(Fn801A65D4Owner *owner) {
    int index;

    for (index = 0; index < 16; index++) {
        void *resource =
            owner->inner_24->slots_20C[(unsigned short)index];

        if (resource != 0) {
            task_release(resource);
            owner->inner_24->slots_20C[(unsigned short)index] = 0;
        }
    }
}

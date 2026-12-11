typedef struct CardMenuCloseDisplaysInner {
    char pad_00[0x20C];
    void *slots_20C[16];
} CardMenuCloseDisplaysInner;

typedef struct CardMenuCloseDisplaysOwner {
    char pad_00[0x24];
    CardMenuCloseDisplaysInner *inner_24;
} CardMenuCloseDisplaysOwner;

extern void task_release(void *resource);

void card_menu_close_displays(CardMenuCloseDisplaysOwner *owner) {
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

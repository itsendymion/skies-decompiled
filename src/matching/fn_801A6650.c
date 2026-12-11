typedef struct CardMenuCloseDisplayInner {
    char pad_00[0x20C];
    void *slots_20C[16];
} CardMenuCloseDisplayInner;

typedef struct CardMenuCloseDisplayOwner {
    char pad_00[0x24];
    CardMenuCloseDisplayInner *inner_24;
} CardMenuCloseDisplayOwner;

extern void task_release(void *resource);

void card_menu_close_display(CardMenuCloseDisplayOwner *owner, unsigned short index) {
    void *resource = owner->inner_24->slots_20C[index];

    if (resource != 0) {
        task_release(resource);
        owner->inner_24->slots_20C[index] = 0;
    }
}

typedef struct Fn801A6650Inner {
    char pad_00[0x20C];
    void *slots_20C[16];
} Fn801A6650Inner;

typedef struct Fn801A6650Owner {
    char pad_00[0x24];
    Fn801A6650Inner *inner_24;
} Fn801A6650Owner;

extern void task_release(void *resource);

void card_menu_close_display(Fn801A6650Owner *owner, unsigned short index) {
    void *resource = owner->inner_24->slots_20C[index];

    if (resource != 0) {
        task_release(resource);
        owner->inner_24->slots_20C[index] = 0;
    }
}

typedef unsigned short u16;

typedef struct Fn801C3A90Inner {
    char pad0[0x1f8];
    void *slots[1];
} Fn801C3A90Inner;

typedef struct Fn801C3A90Owner {
    char pad0[0x24];
    Fn801C3A90Inner *inner;
} Fn801C3A90Owner;

extern void task_release(void *resource);

/*
 * Releases the child task in slot `index` of owner->inner (+0x24 -> +0x1F8)
 * through task_release and clears the slot. No bounds check on index.
 */
void shop_release_child_task_slot(Fn801C3A90Owner *owner, u16 index) {
    void *resource = owner->inner->slots[index];

    if (resource != 0) {
        task_release(resource);
        owner->inner->slots[index] = 0;
    }
}

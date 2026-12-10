typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ResourceState {
    u8 pad_00[0x46];
    u16 state_46;
} ResourceState;

typedef struct ResourceOwner {
    u8 pad_00[0x24];
    u8 *table;
} ResourceOwner;

static inline int ResourceActive(void *resource) {
    if (resource == 0) {
        return 0;
    }
    if (((ResourceState *)resource)->state_46 == 0) {
        return 0;
    }
    return 1;
}

int shop_any_child_visual_active(ResourceOwner *owner) {
    int index;

    for (index = 0; index < 19; index++) {
        void *entry = *(void **)(owner->table + 0x1F8 + index * 4);
        void *resource;

        if (entry != 0) {
            resource = *(void **)((u8 *)entry + 0x28);
            if (resource != 0 && ResourceActive(resource)) {
                return 1;
            }

            resource = *(void **)((u8 *)entry + 0x2C);
            if (resource != 0 && ResourceActive(resource)) {
                return 1;
            }
        }
    }

    return 0;
}

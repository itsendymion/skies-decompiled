typedef signed int s32;
typedef signed short s16;
typedef unsigned short u16;

typedef struct TextureSlotManagerCreateSlot {
    s32 state_00;
    void *handle_04;
    void *key_08;
    void *resource_0C;
    void *field_10;
    void *resource_14;
    void *field_18;
    u16 field_1C;
    s16 field_1E;
    s16 x_20;
    s16 y_22;
} TextureSlotManagerCreateSlot;

typedef struct TextureSlotManagerCreateManager {
    TextureSlotManagerCreateSlot *slots_00;
    s16 slot_count_04;
    s16 active_count_06;
} TextureSlotManagerCreateManager;

extern void *arena_allocate_tracked(s32 size);

/*
 * Creates a resource-slot manager with `count` free 0x24-byte slots.
 * Returns 0 when the allocation fails (counts are then left unchanged).
 */
s32 texture_slot_manager_create(TextureSlotManagerCreateManager *manager, s32 count) {
    TextureSlotManagerCreateSlot *slot;
    s32 i;

    slot = arena_allocate_tracked((s16)count * sizeof(TextureSlotManagerCreateSlot));
    manager->slots_00 = slot;
    if (slot == 0) {
        return 0;
    }

    for (i = 0; i < (s16)count; i++) {
        slot->state_00 = -1;
        slot++;
    }

    manager->slot_count_04 = count;
    manager->active_count_06 = 0;
    return 1;
}

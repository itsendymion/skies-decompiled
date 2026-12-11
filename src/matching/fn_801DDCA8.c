typedef signed int s32;
typedef signed short s16;

typedef struct TextureSlotManagerDestroySlot {
    s32 state_00;
    void *handle_04;
    void *key_08;
    void *resource_0C;
    void *field_10;
    void *resource_14;
    void *field_18;
    unsigned short field_1C;
    s16 field_1E;
    s16 x_20;
    s16 y_22;
} TextureSlotManagerDestroySlot;

typedef struct TextureSlotManagerDestroyManager {
    TextureSlotManagerDestroySlot *slots_00;
    s16 slot_count_04;
    s16 active_count_06;
} TextureSlotManagerDestroyManager;

extern void arena_free_list0_clone(void *arg0);
extern void texcoord_table_free(void *arg0);

/*
 * Destroys a resource-slot manager: releases the handles and buffers of
 * every referenced slot, then frees the slot array and zeroes the manager.
 */
void texture_slot_manager_destroy(TextureSlotManagerDestroyManager *manager) {
    TextureSlotManagerDestroySlot *slot;
    s32 count;

    if (manager->active_count_06 != 0) {
        slot = manager->slots_00;
        count = manager->slot_count_04;
        while (count > 0) {
            if (slot->state_00 > 0) {
                if (slot->handle_04 != 0) {
                    texcoord_table_free(slot->handle_04);
                    slot->handle_04 = 0;
                }
                if (slot->field_10 != 0) {
                    arena_free_list0_clone(slot->field_10);
                    slot->field_10 = 0;
                }
                if (slot->field_18 != 0) {
                    arena_free_list0_clone(slot->field_18);
                    slot->field_18 = 0;
                }
            }
            slot++;
            count--;
        }
    }

    arena_free_list0_clone(manager->slots_00);
    manager->slots_00 = 0;
    manager->slot_count_04 = 0;
    manager->active_count_06 = 0;
}

typedef signed int s32;
typedef signed short s16;
typedef unsigned short u16;

typedef struct TextureSlotReleaseSlot {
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
} TextureSlotReleaseSlot;

typedef struct TextureSlotReleaseManager {
    TextureSlotReleaseSlot *slots_00;
    s16 slot_count_04;
    s16 active_count_06;
} TextureSlotReleaseManager;

extern void arena_free_list0_clone(void *arg0);
extern void texcoord_table_free(void *arg0);

s32 texture_slot_release(void *arg0, void *arg1) {
    TextureSlotReleaseManager *manager;
    void **handle;
    TextureSlotReleaseSlot *slot;
    TextureSlotReleaseSlot *base;
    s32 result;

    manager = (TextureSlotReleaseManager *)arg0;
    handle = (void **)arg1;
    result = -1;
    slot = (TextureSlotReleaseSlot *)((char *)handle - 4);
    base = manager->slots_00;
    if ((slot >= base) && (slot < (base + manager->slot_count_04)) &&
        ((((char *)slot - (char *)base) % sizeof(TextureSlotReleaseSlot)) == 0)) {
        if (slot->state_00 > 0) {
            slot->state_00--;
            result = slot->state_00;
            if (result == 0) {
                slot->state_00 = -1;
                if (handle[0] != 0) {
                    texcoord_table_free(handle[0]);
                    handle[0] = 0;
                }
                if (handle[3] != 0) {
                    arena_free_list0_clone(handle[3]);
                    handle[3] = 0;
                }
                if (handle[5] != 0) {
                    arena_free_list0_clone(handle[5]);
                    handle[5] = 0;
                }
                manager->active_count_06--;
            }
        }
    }

    return result;
}

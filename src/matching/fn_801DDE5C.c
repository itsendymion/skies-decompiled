typedef struct TextureSlotFreeBuffersSlot {
    void *handle_00;
    void *key_04;
    void *resource_08;
    void *field_0C;
    void *field_10;
    void *resource_14;
    unsigned short field_18;
    signed short field_1A;
    signed short field_1C;
    signed short field_1E;
} TextureSlotFreeBuffersSlot;

extern void arena_free_list0_clone(void *arg0);
extern void texcoord_table_free(void *arg0);
extern void *texcoord_table_build(void *arg0);
extern void *texture_slot_sample_grid(unsigned short *arg0, void *arg1, signed short arg2, signed short arg3);

/*
 * Frees the handle and buffers behind a public slot handle (slot + 4)
 * without touching the reference count.
 */
void texture_slot_free_buffers(TextureSlotFreeBuffersSlot *slot) {
    if (slot->handle_00 != 0) {
        texcoord_table_free(slot->handle_00);
        slot->handle_00 = 0;
    }

    if (slot->field_0C != 0) {
        arena_free_list0_clone(slot->field_0C);
        slot->field_0C = 0;
    }

    if (slot->resource_14 != 0) {
        arena_free_list0_clone(slot->resource_14);
        slot->resource_14 = 0;
    }
}

/*
 * Re-initialises a slot through its public handle, rebuilding the handle
 * and sample grid from the stored position.
 */
void texture_slot_init_buffers(TextureSlotFreeBuffersSlot *slot, void *key, void *resource, void *arg3) {
    slot->handle_00 = 0;
    slot->key_04 = key;
    slot->resource_08 = resource;
    slot->field_10 = arg3;
    slot->resource_14 = 0;
    slot->field_1A = -1;
    slot->field_0C = 0;
    slot->handle_00 = texcoord_table_build((char *)key + 8);
    slot->resource_14 = texture_slot_sample_grid(&slot->field_18, arg3, slot->field_1C, slot->field_1E);
}

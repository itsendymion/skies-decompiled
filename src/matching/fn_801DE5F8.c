typedef signed int s32;
typedef signed short s16;

typedef struct TextureSlotDrawModelResource {
    char pad_00[4];
    s32 count_04;
} TextureSlotDrawModelResource;

typedef struct TextureSlotDrawModelEntry {
    s16 x_00;
    s16 y_02;
    s32 record_04;
} TextureSlotDrawModelEntry;

typedef struct TextureSlotDrawModelTable {
    void *base_00;
} TextureSlotDrawModelTable;

typedef struct TextureSlotDrawModelSlot {
    void *handle_00;
    void *key_04;
    TextureSlotDrawModelResource *resource_08;
    void *field_0C;
    TextureSlotDrawModelTable *table_10;
    TextureSlotDrawModelEntry *entries_14;
    s16 field_18;
    s16 field_1A;
    s16 field_1C;
    s16 field_1E;
} TextureSlotDrawModelSlot;

typedef struct TextureSlotDrawModelCacheValue {
    void *pointer_00;
    s32 count_04;
} TextureSlotDrawModelCacheValue;

extern void texcoord_table_apply(void *handle, s32 x, s32 y);
extern void fn_8024DA8C(void);
extern void render_texture_select_list(void *resource);
extern void model_draw_with_staged_command(s32 kind, void *handle);

void texture_slot_draw_model(s32 kind, TextureSlotDrawModelSlot *slot, s16 index)
{
    void *handle;
    TextureSlotDrawModelResource *resource;
    TextureSlotDrawModelTable *table;
    TextureSlotDrawModelEntry *entry;
    TextureSlotDrawModelCacheValue cache;
    s32 record;

    if (index >= 0) {
        resource = slot->resource_08;
        table = slot->table_10;
        cache.count_04 = resource->count_04;

        if (index >= slot->field_18) {
            index = 0;
        }

        if (slot->handle_00 != 0) {
            entry = &slot->entries_14[index];
            record = entry->record_04;
            handle = slot->key_04;
            if (index != slot->field_1A) {
                slot->field_1A = index;
                texcoord_table_apply(slot->handle_00, entry->x_00, entry->y_02);
            }
        } else if (slot->field_0C == 0) {
            record = resource->count_04 * index;
            handle = slot->key_04;
        }

        fn_8024DA8C();
        cache.pointer_00 = (char *)table->base_00 + record * 0xC;
        render_texture_select_list(&cache);
        model_draw_with_staged_command(kind, handle);
    }
}

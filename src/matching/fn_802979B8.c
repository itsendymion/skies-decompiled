typedef unsigned int u32;

typedef struct RenderTextureReleaseAllSlotsSlot {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    unsigned char pad_24[0x24];
} RenderTextureReleaseAllSlotsSlot;

typedef struct RenderTextureReleaseAllSlotsRecord {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
    u32 field_14;
} RenderTextureReleaseAllSlotsRecord;

typedef struct RenderTextureReleaseAllSlotsCache {
    unsigned char pad_00[0x48];
    int field_48;
} RenderTextureReleaseAllSlotsCache;

extern int render_texture_live_count;
extern int texture_slot_count;
extern RenderTextureReleaseAllSlotsSlot *texture_slot_table;
extern int texture_record_count;
extern RenderTextureReleaseAllSlotsRecord *texture_record_table;
extern RenderTextureReleaseAllSlotsCache render_state_current;

extern int render_texture_free_image(void *arg0);

void render_texture_release_all_slots(void) {
    int i;
    RenderTextureReleaseAllSlotsSlot *slot;
    RenderTextureReleaseAllSlotsRecord *record;

    slot = texture_slot_table;
    for (i = 0; i < texture_slot_count; i++, slot++) {
        if (slot->field_00 != 0xFFFFFFFFU) {
            render_texture_free_image((unsigned char *)slot + 4);
        }
        slot->field_00 = 0xFFFFFFFFU;
        slot->field_04 = 0;
        slot->field_08 = 0;
        slot->field_0C = 0;
        slot->field_10 = 0;
        slot->field_14 = 0;
        slot->field_18 = 0;
        slot->field_1C = 0;
        slot->field_20 = 0;
    }

    record = texture_record_table;
    for (i = 0; i < texture_record_count; i++, record++) {
        record->field_08 = 0xFFFFFFFFU;
        record->field_00 = 0;
        record->field_04 = 0;
        record->field_0C = 0;
        record->field_10 = 0;
        record->field_14 = 0;
    }

    render_texture_live_count = 0;
    render_state_current.field_48 = -1;
}

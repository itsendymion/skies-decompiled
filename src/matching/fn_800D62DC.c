typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct OverlayAttachTextureTableEntry {
    s16 field_00;
    s16 resource_index_02;
    u32 field_04;
} OverlayAttachTextureTableEntry;

typedef struct OverlayAttachTextureTableRecord {
    u16 flags_00;
    s16 count_02;
    OverlayAttachTextureTableEntry entries_04[1];
} OverlayAttachTextureTableRecord;

typedef struct OverlayAttachTextureTableResourceValue {
    u32 value_00;
} OverlayAttachTextureTableResourceValue;

typedef struct OverlayAttachTextureTableResource {
    char pad_00[0xC];
    OverlayAttachTextureTableResourceValue* value_0C;
} OverlayAttachTextureTableResource;

typedef struct OverlayAttachTextureTableResourceEntry {
    char pad_00[0x8];
    OverlayAttachTextureTableResource* resource_08;
} OverlayAttachTextureTableResourceEntry;

typedef struct OverlayAttachTextureTableResourceTable {
    OverlayAttachTextureTableResourceEntry* entries_00;
} OverlayAttachTextureTableResourceTable;

typedef struct OverlayAttachTextureTableState {
    char pad_000[0x34];
    int mode_034;
    char pad_038[0xC8];
    OverlayAttachTextureTableResourceTable* resources_100;
    char pad_104[0x84];
    u32 flags_188;
    char pad_18C[0x74];
    s16 active_200;
    s16 count_202;
    char pad_204[0x38];
    u32 resource_value_23C;
    char pad_240[0x20];
    OverlayAttachTextureTableRecord* record_260;
} OverlayAttachTextureTableState;

int overlay_attach_texture_table(void* context, OverlayAttachTextureTableState* state,
                 OverlayAttachTextureTableRecord* record, int index) {
    s16 requested = index;
    int result = 0;
    OverlayAttachTextureTableEntry* entries;
    OverlayAttachTextureTableResourceEntry* resource_entries;
    OverlayAttachTextureTableResource* resource;
    s16 resource_index;

    index = ((record->count_02 - 1) * 8 + 0xC) / 4;
    if (index == requested) {
        state->record_260 = record;
        result = 6;
        if ((record->flags_00 & 0x8000) != 0) {
            result = 10;
        }
        state->mode_034 = result;
        state->active_200 = 0;
        state->count_202 = record->entries_04[0].field_00;

        entries = state->record_260->entries_04;
        entries += state->active_200;
        resource_index = entries->resource_index_02;
        if (resource_index >= 0) {
            resource_entries = state->resources_100->entries_00;
            resource = *(OverlayAttachTextureTableResource**)(
                (char*)resource_entries + resource_index * 0xC + 8);
            state->resource_value_23C = resource->value_0C->value_00;
        } else {
            state->resource_value_23C = -1;
        }

        state->flags_188 |= 1;
        result = 1;
    }
    return result;
}

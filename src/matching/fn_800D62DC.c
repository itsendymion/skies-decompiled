typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn800D62DCEntry {
    s16 field_00;
    s16 resource_index_02;
    u32 field_04;
} Fn800D62DCEntry;

typedef struct Fn800D62DCRecord {
    u16 flags_00;
    s16 count_02;
    Fn800D62DCEntry entries_04[1];
} Fn800D62DCRecord;

typedef struct Fn800D62DCResourceValue {
    u32 value_00;
} Fn800D62DCResourceValue;

typedef struct Fn800D62DCResource {
    char pad_00[0xC];
    Fn800D62DCResourceValue* value_0C;
} Fn800D62DCResource;

typedef struct Fn800D62DCResourceEntry {
    char pad_00[0x8];
    Fn800D62DCResource* resource_08;
} Fn800D62DCResourceEntry;

typedef struct Fn800D62DCResourceTable {
    Fn800D62DCResourceEntry* entries_00;
} Fn800D62DCResourceTable;

typedef struct Fn800D62DCState {
    char pad_000[0x34];
    int mode_034;
    char pad_038[0xC8];
    Fn800D62DCResourceTable* resources_100;
    char pad_104[0x84];
    u32 flags_188;
    char pad_18C[0x74];
    s16 active_200;
    s16 count_202;
    char pad_204[0x38];
    u32 resource_value_23C;
    char pad_240[0x20];
    Fn800D62DCRecord* record_260;
} Fn800D62DCState;

int overlay_attach_texture_table(void* context, Fn800D62DCState* state,
                 Fn800D62DCRecord* record, int index) {
    s16 requested = index;
    int result = 0;
    Fn800D62DCEntry* entries;
    Fn800D62DCResourceEntry* resource_entries;
    Fn800D62DCResource* resource;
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
            resource = *(Fn800D62DCResource**)(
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

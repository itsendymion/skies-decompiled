typedef signed int s32;
typedef unsigned int u32;

typedef struct ResourceRecord {
    void* field_0;
    u32 field_4;
    void* field_8;
} ResourceRecord;

typedef struct ResourceTable {
    ResourceRecord* records;
} ResourceTable;

typedef struct CacheEntry {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    void* object;
    u32 ref_count;
    u32 field_14;
} CacheEntry;

typedef struct CacheObject {
    char pad[0x44];
    u32 ref_count;
} CacheObject;

extern CacheEntry* texture_record_table;
extern s32 render_texture_find_record_by_key_and_mode(void*, u32);
extern s32 render_texture_take_free_record(CacheEntry**, CacheEntry**);
extern void render_texture_pack_hardware_words(CacheEntry*);

s32 render_texture_resolve_shared_entry(ResourceTable* table, u32 resource_index, void** output,
                 u32* output_mode) {
    ResourceRecord* records;
    ResourceRecord* record;
    CacheEntry* previous;
    u32* saved_output_mode;
    CacheEntry* entry;
    s32 index;
    u32 flags;
    u32 previous_offset;

    saved_output_mode = output_mode;
    records = table->records;
    record = &records[resource_index];
    flags = record->field_4;

    if ((flags & 0x10000) && (resource_index != 0)) {
        previous_offset = (resource_index - 1) * sizeof(ResourceRecord) + 8;
        output_mode = record->field_8;
        *saved_output_mode = (u32)output_mode >> 26;
        previous = *(CacheEntry**)((u32)records + previous_offset);
        *output = *(void**)previous->object;
        index = render_texture_find_record_by_key_and_mode(*output, *saved_output_mode);

        if (index < 0) {
            if (render_texture_take_free_record(&entry, 0) < 0) {
                return -1;
            }
            record->field_8 = entry;
            entry->field_8 = *saved_output_mode;
            entry->object = previous->object;
            entry->ref_count = 1;
            ((CacheObject*)entry->object)->ref_count++;
            entry->field_14 = previous->field_14;
            render_texture_pack_hardware_words(entry);
        } else {
            record->field_8 = entry = texture_record_table + index;
            ((CacheObject*)entry->object)->ref_count++;
            entry->ref_count++;
        }
        return 1;
    }

    if (flags & 0x800000) {
        *output = record->field_8;
        *saved_output_mode = -1;
    } else if (flags & 0x1000000) {
        *output = (void*)((u32)record->field_8 & 0x3FFFFFF);
        *saved_output_mode = (u32)record->field_8 >> 26;
    } else {
        *output = (void*)-1;
        *saved_output_mode = (u32)record->field_8 >> 26;
    }
    return 0;
}

typedef unsigned int u32;
typedef signed int s32;

typedef struct RenderTextureBindRecordToEntryWrapperResource {
    unsigned char data[0x18];
} RenderTextureBindRecordToEntryWrapperResource;

typedef struct RenderTextureBindRecordToEntryWrapperRecord {
    u32 value;
    s32 flags;
    RenderTextureBindRecordToEntryWrapperResource *resource;
} RenderTextureBindRecordToEntryWrapperRecord;

typedef struct RenderTextureBindRecordToEntryWrapperObject {
    RenderTextureBindRecordToEntryWrapperRecord *records;
} RenderTextureBindRecordToEntryWrapperObject;

extern RenderTextureBindRecordToEntryWrapperResource *texture_record_table;

void render_texture_bind_record_to_entry_wrapper(RenderTextureBindRecordToEntryWrapperObject *object, int record_index, int resource_index) {
    object->records[record_index].resource = &texture_record_table[resource_index];
    object->records[record_index].flags |= 0x200000;
}

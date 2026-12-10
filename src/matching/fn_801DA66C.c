typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct BridgeTagEntry {
    u32 tag;
    u32 field_04;
    s16 index;
    u16 field_0a;
} BridgeTagEntry;

typedef struct TaggedBridgeObject {
    u32 tag;
} TaggedBridgeObject;

extern BridgeTagEntry model_chunk_kinds[8];

s32 model_file_chunk_kind(TaggedBridgeObject* object) {
    u32 tag = object->tag;
    s32 remaining = 8;
    BridgeTagEntry* entry = model_chunk_kinds;

    do {
        if (tag == entry->tag) {
            return entry->index;
        }
        entry++;
    } while (--remaining > 0);

    return -1;
}

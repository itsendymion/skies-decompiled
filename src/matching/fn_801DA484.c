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

typedef struct BridgeObject {
    u32 tag;
    void* field_04;
} BridgeObject;

extern BridgeTagEntry model_chunk_kinds[8];

static inline s16 lookup_tag(u32 tag) {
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

void* model_file_chunk_word4(BridgeObject* object) {
    s16 index = lookup_tag(object->tag);

    if (index < 0) {
        return object->field_04;
    }
    return object->field_04;
}

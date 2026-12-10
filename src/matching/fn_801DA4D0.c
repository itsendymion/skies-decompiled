typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;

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

static inline s16 lookup_tag(const TaggedBridgeObject* object) {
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

s32 model_file_chunk_kind_and_word4(TaggedBridgeObject* object) {
    s16 index = lookup_tag(object);

    if (index < 0) {
        return object->tag;
    }
    return 0;
}

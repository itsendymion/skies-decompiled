typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

/* Count-prefixed list of file offsets, patched in place to pointers. */
typedef struct OffsetList {
    s32 count;
    u32 items[1];
} OffsetList;

typedef struct Chunk {
    u8 header_00[8];
    u8 body_08[1];
} Chunk;

typedef struct RelocatableTable {
    void *entries;
    s32 count;
} RelocatableTable;

typedef struct Record {
    u8 pad_00[8];
    u32 pointer_08;
    u32 pointer_0C;
    u32 pointer_10;
    OffsetList *chunks_14;
    OffsetList *chunks_18;
    OffsetList *chunks_1C;
    RelocatableTable *table_20;
    u8 pad_24[0x44];
} Record;

typedef struct Header {
    s32 count;
    Record *records;
} Header;

extern s16 model_file_resolve_chunk(void *chunk);
extern void model_chunk_apply_pof0(Chunk *chunk);
extern void model_file_relocate_texture_list(RelocatableTable *table, u32 base);

static inline void relocate_items(OffsetList *list, u32 base)
{
    s32 j;

    for (j = 0; j < list->count; j++) {
        if (list->items[j] != 0) {
            list->items[j] += base;
        }
    }
}

/* Registers each chunk and skips its tag word when it is a known kind. */
static inline void advance_chunks(OffsetList *list)
{
    u32 *item;
    s32 count;
    s32 k;

    count = list->count;
    item = list->items;
    for (k = 0; k < count; item++, k++) {
        if (*item != 0) {
            if (model_file_resolve_chunk((void *)*item) >= 0) {
                *item = *item + 4;
            }
        }
    }
}

static inline void visit_chunks(OffsetList *list)
{
    s32 count;
    s32 k;
    u32 *item;

    count = list->count;
    item = list->items;
    for (k = 0; k < count; item++, k++) {
        if (*item != 0) {
            model_file_resolve_chunk((void *)*item);
        }
    }
}

/* Binds each chunk and replaces the entry with its body. */
static inline void bind_chunks(OffsetList *list)
{
    Chunk *chunk;
    s32 count;
    s32 k;
    u32 *item;

    count = list->count;
    item = list->items;
    for (k = 0; k < count; item++, k++) {
        chunk = (Chunk *)*item;
        if (chunk != 0) {
            model_chunk_apply_pof0(chunk);
            if (chunk == 0) {
                *item = (u32)chunk;
            } else {
                *item = (u32)chunk->body_08;
            }
        }
    }
}

void model_load_relocate_mld(Header *header)
{
    Record *record;
    s32 i;

    if (header->records == 0) {
        return;
    }
    record = header->records = (Record *)((u32)header->records + (u32)header);
    for (i = 0; i < header->count; record++, i++) {
        if (record->pointer_08 != 0) {
            record->pointer_08 += (u32)header;
        }
        if (record->pointer_0C != 0) {
            record->pointer_0C += (u32)header;
        }
        if (record->pointer_10 != 0) {
            record->pointer_10 += (u32)header;
        }
        if (record->chunks_14 != 0) {
            record->chunks_14 = (OffsetList *)((u32)record->chunks_14 + (u32)header);
            relocate_items(record->chunks_14, (u32)header);
            advance_chunks(record->chunks_14);
        }
        if (record->chunks_18 != 0) {
            record->chunks_18 = (OffsetList *)((u32)record->chunks_18 + (u32)header);
            relocate_items(record->chunks_18, (u32)header);
            visit_chunks(record->chunks_18);
        }
        if (record->chunks_1C != 0) {
            record->chunks_1C = (OffsetList *)((u32)record->chunks_1C + (u32)header);
            relocate_items(record->chunks_1C, (u32)header);
            bind_chunks(record->chunks_1C);
        }
        if (record->table_20 != 0) {
            record->table_20 = (RelocatableTable *)((u32)record->table_20 + (u32)header);
            model_file_relocate_texture_list(record->table_20, (u32)header);
        }
    }
}

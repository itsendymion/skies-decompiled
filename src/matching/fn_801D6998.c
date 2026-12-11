typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SpriteFileIndexEntry {
    u8 *base_00;
    u32 link_04;
} SpriteFileIndexEntry;

typedef struct SpriteFileIndexResource {
    u8 *data_00;
    s32 count_04;
    u32 *offsets_08;
    u32 *table_0C;
    u8 *file_10;
} SpriteFileIndexResource;

extern void *arena_allocate_tracked(s32 size);

static inline void index_resource_entries(SpriteFileIndexResource *resource, u8 *file)
{
    SpriteFileIndexEntry *entry;
    s32 i;
    s32 j;

    resource->file_10 = file;
    resource->count_04 = *(s32 *)resource->file_10;
    resource->data_00 = resource->file_10 + (resource->count_04 + 1) * 4;
    resource->offsets_08 = (u32 *)(resource->file_10 + 4);
    resource->table_0C = arena_allocate_tracked(resource->count_04 * 4);
    for (i = 0; i < resource->count_04; i++) {
        resource->table_0C[i] = 0;
    }
    for (j = 0; j < resource->count_04; j++) {
        entry = (SpriteFileIndexEntry *)(resource->data_00 + resource->offsets_08[j]);
        entry->base_00 = resource->data_00;
        /* file-relative offset -> absolute pointer */
        entry->link_04 += (u32)resource->file_10;
    }
}

/*
 * Indexes a packed {count, offsets[], data} file in place: fills the
 * 0x14-byte wrapper, allocates a zeroed per-entry table and relocates each
 * entry's +0x04 offset into a pointer.
 */
void sprite_file_index(SpriteFileIndexResource *resource, u8 *file)
{
    index_resource_entries(resource, file);
}

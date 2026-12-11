typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SpriteFileIndexFromAramEntry {
    u8 *base_00;
    u32 link_04;
} SpriteFileIndexFromAramEntry;

typedef struct SpriteFileIndexFromAramResource {
    u8 *data_00;
    s32 count_04;
    u32 *offsets_08;
    u32 *table_0C;
    u8 *file_10;
} SpriteFileIndexFromAramResource;

extern void *aram_cache_read_back(s32 index);
extern void *arena_allocate_tracked(s32 size);

static inline void index_resource_entries(SpriteFileIndexFromAramResource *resource, s32 index)
{
    SpriteFileIndexFromAramEntry *entry;
    s32 i;
    s32 j;

    resource->file_10 = aram_cache_read_back(index);
    resource->count_04 = *(s32 *)resource->file_10;
    resource->data_00 = resource->file_10 + (resource->count_04 + 1) * 4;
    resource->offsets_08 = (u32 *)(resource->file_10 + 4);
    resource->table_0C = arena_allocate_tracked(resource->count_04 * 4);
    for (i = 0; i < resource->count_04; i++) {
        resource->table_0C[i] = 0;
    }
    for (j = 0; j < resource->count_04; j++) {
        entry = (SpriteFileIndexFromAramEntry *)(resource->data_00 + resource->offsets_08[j]);
        entry->base_00 = resource->data_00;
        /* file-relative offset -> absolute pointer */
        entry->link_04 += (u32)resource->file_10;
    }
}

/*
 * Same as sprite_file_index, but fetches the file from ARAM directory entry
 * `index` first (aram_cache_read_back; its result is not null-checked).
 */
void sprite_file_index_from_aram(SpriteFileIndexFromAramResource *resource, s32 index)
{
    index_resource_entries(resource, index);
}

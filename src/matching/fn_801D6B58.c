typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SpriteFileLoadByPathEntry {
    u8 *base_00;
    u32 link_04;
} SpriteFileLoadByPathEntry;

typedef struct SpriteFileLoadByPathResource {
    u8 *data_00;
    s32 count_04;
    u32 *offsets_08;
    u32 *table_0C;
    u8 *file_10;
} SpriteFileLoadByPathResource;

extern u8 *file_load_whole(const char *path);
extern void *arena_allocate_tracked(s32 size);

static inline void index_resource_entries(SpriteFileLoadByPathResource *resource, const char *path)
{
    SpriteFileLoadByPathEntry *entry;
    s32 i;
    s32 j;

    resource->file_10 = file_load_whole(path);
    resource->count_04 = *(s32 *)resource->file_10;
    resource->data_00 = resource->file_10 + (resource->count_04 + 1) * 4;
    resource->offsets_08 = (u32 *)(resource->file_10 + 4);
    resource->table_0C = arena_allocate_tracked(resource->count_04 * 4);
    for (i = 0; i < resource->count_04; i++) {
        resource->table_0C[i] = 0;
    }
    for (j = 0; j < resource->count_04; j++) {
        entry = (SpriteFileLoadByPathEntry *)(resource->data_00 + resource->offsets_08[j]);
        entry->base_00 = resource->data_00;
        entry->link_04 += (u32)resource->file_10;
    }
}

void sprite_file_load_by_path(SpriteFileLoadByPathResource *resource, const char *path)
{
    index_resource_entries(resource, path);
}

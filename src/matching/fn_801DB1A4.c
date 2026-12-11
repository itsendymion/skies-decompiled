typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ModelLoadFromAramCacheResource {
    u8 data_00[0x10];
    u32 tableOffset_10;
} ModelLoadFromAramCacheResource;

extern s32 aram_cache_has_resource(s32 resourceIndex);
extern ModelLoadFromAramCacheResource *aram_cache_read_back(s32 resourceIndex);
extern void fn_80250850(void);
extern s32 texture_cache_register_archive_texture(s32 index, void *resource);
extern void *arena_resize_any_list(void *value, u32 size);
extern void model_load_relocate_mld(void *resource);

void *model_load_from_aram_cache(s32 resourceIndex) {
    s32 index;
    ModelLoadFromAramCacheResource *resource;

    if (aram_cache_has_resource(resourceIndex) != 0) {
        resource = aram_cache_read_back(resourceIndex);
        fn_80250850();
        index = 0;
        do {
            if (texture_cache_register_archive_texture(index, resource) == 0) {
                u32 size = resource->tableOffset_10;
                u32 entriesSize = *(u32 *)(size + (u32)resource) * 0x2C;

                size = entriesSize + size;
                resource = arena_resize_any_list(resource, size + 4);
                break;
            }
            index++;
        } while (1);

        model_load_relocate_mld(resource);
        return resource;
    }
    return 0;
}

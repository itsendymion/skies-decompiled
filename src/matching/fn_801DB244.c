typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ModelLoadWithTexturesResource {
    u8 data_00[0x10];
    u32 tableOffset_10;
} ModelLoadWithTexturesResource;

extern ModelLoadWithTexturesResource *file_load_whole(void *value);
extern void fn_80250850(void);
extern s32 texture_cache_register_archive_texture(s32 index, void *resource);
extern void *arena_resize_any_list(void *value, u32 size);
extern void model_load_relocate_mld(void *resource);

void *model_load_with_textures(void *value) {
    s32 index;
    ModelLoadWithTexturesResource *resource;

    resource = file_load_whole(value);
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

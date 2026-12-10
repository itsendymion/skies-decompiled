typedef signed int s32;

extern void* file_load_whole(void* source);
extern s32 texture_cache_register_archive_texture(s32 index, void* object);
extern void model_load_relocate_mld(void* object);

void* model_file_load_and_relocate(void* source) {
    s32 index;
    void* object = file_load_whole(source);
    index = 0;

    do {
        if (texture_cache_register_archive_texture(index, object) == 0) {
            break;
        }
        index++;
    } while (1);

    model_load_relocate_mld(object);
    return object;
}

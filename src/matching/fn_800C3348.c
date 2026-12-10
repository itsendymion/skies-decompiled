typedef signed int s32;
typedef unsigned char u8;

extern char route_archive_path[];
extern void *route_archive_sprites;
extern void *route_archive;
extern void *route_archive_model;

extern void *archive_load_whole(char *path);
extern s32 archive_member_size(void *archive, s32 index);
extern s32 archive_total_size(void *archive);
extern void *arena_allocate_tracked(s32 size);
extern void *archive_member_data(void *archive, s32 index);
extern void words_copy_block(void *dst, void *src, s32 size);
extern void *arena_allocate_or_move_list0(void *archive, s32 size);
extern void *model_load_register_textures(void *data);
extern void texture_cache_register_list(void *model);
extern void sprite_file_index(void *object, void *entry);

void route_archive_load(void) {
    void *archive;
    void *copy;
    void *entry;
    s32 first_entry;
    s32 first;
    s32 end;

    archive = archive_load_whole(route_archive_path);
    route_archive = archive;

    first = archive_member_size(archive, 1);
    end = archive_total_size(route_archive);

    copy = arena_allocate_tracked(first);
    entry = archive_member_data(route_archive, 1);
    words_copy_block(copy, entry, first);

    route_archive = arena_allocate_or_move_list0(route_archive, end - first);

    route_archive_model = model_load_register_textures(copy);
    texture_cache_register_list(
        *(void **)(*(u8 **)((u8 *)route_archive_model + 4) + 0x20));

    route_archive_sprites = arena_allocate_tracked(0x14);
    first_entry = (s32)archive_member_data(route_archive, 0);
    sprite_file_index(route_archive_sprites, (void *)first_entry);
}

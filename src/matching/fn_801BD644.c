typedef signed int s32;

typedef struct WantedListLoadArchiveArchive {
    char pad_00[4];
    signed short count_04;
    char pad_06[2];
} WantedListLoadArchiveArchive;

typedef struct WantedListLoadArchiveResourceOwner {
    char pad_00[0x20];
    void *model_20;
} WantedListLoadArchiveResourceOwner;

typedef struct WantedListLoadArchiveResource {
    char pad_00[4];
    WantedListLoadArchiveResourceOwner *owner_04;
} WantedListLoadArchiveResource;

extern char wanted_list_load_archive_path[];
extern void *wanted_list_sprites2;
extern void *wanted_list_sprites;
extern WantedListLoadArchiveArchive *wanted_list_archive;
extern WantedListLoadArchiveResource *wanted_list_sprite_model;

extern WantedListLoadArchiveArchive *archive_load_whole(char *path);
extern s32 archive_member_size(WantedListLoadArchiveArchive *archive, s32 index);
extern s32 archive_total_size(WantedListLoadArchiveArchive *archive);
extern void *arena_allocate_tracked(s32 size);
extern void *archive_member_data(WantedListLoadArchiveArchive *archive, s32 index);
extern void words_copy_block(void *dst, void *src, s32 size);
extern WantedListLoadArchiveArchive *arena_allocate_or_move_list0(WantedListLoadArchiveArchive *archive, s32 size);
extern WantedListLoadArchiveResource *model_load_register_textures(void *arg0);
extern void texture_cache_register_list(void *model);
extern void sprite_file_index(void *arg0, void *arg1);

/* Loads "/field/wanted.mll": copies entry 2 into a relocatable model
 * resource, trims the archive and wraps entries 0 and 1.
 */
void wanted_list_load_archive(void) {
    WantedListLoadArchiveArchive *archive;
    void *copy;
    void *entry;
    s32 first_entry;
    s32 first;
    s32 end;

    archive = archive_load_whole(wanted_list_load_archive_path);
    wanted_list_archive = archive;

    /* size of entry 2 */
    first = archive_member_size(archive, 2);
    end = archive_total_size(wanted_list_archive);

    copy = arena_allocate_tracked(first);
    entry = archive_member_data(wanted_list_archive, 2);
    words_copy_block(copy, entry, first);

    wanted_list_archive = arena_allocate_or_move_list0(wanted_list_archive, end - first);

    wanted_list_sprite_model = model_load_register_textures(copy);
    texture_cache_register_list(wanted_list_sprite_model->owner_04->model_20);

    wanted_list_sprites = arena_allocate_tracked(0x14);
    first_entry = (s32)archive_member_data(wanted_list_archive, 0);
    sprite_file_index(wanted_list_sprites, (void *)first_entry);

    wanted_list_sprites2 = arena_allocate_tracked(0x14);
    entry = archive_member_data(wanted_list_archive, 1);
    sprite_file_index(wanted_list_sprites2, entry);
}

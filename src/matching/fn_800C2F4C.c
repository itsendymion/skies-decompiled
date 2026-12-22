typedef signed int s32;

typedef struct DiscoveryArchiveLoadArchive {
    char pad_00[4];
    signed short count_04;
    char pad_06[2];
} DiscoveryArchiveLoadArchive;

typedef struct DiscoveryArchiveLoadResourceOwner {
    char pad_00[0x20];
    void *model_20;
} DiscoveryArchiveLoadResourceOwner;

typedef struct DiscoveryArchiveLoadResource {
    char pad_00[4];
    DiscoveryArchiveLoadResourceOwner *owner_04;
} DiscoveryArchiveLoadResource;

extern char discovery_archive_load_path[];
extern void *discovery_sprites_1;
extern void *discovery_sprites_0;
extern DiscoveryArchiveLoadArchive *discovery_archive;
extern DiscoveryArchiveLoadResource *menu_sprite_model;

extern DiscoveryArchiveLoadArchive *archive_load_whole(char *path);
extern s32 archive_member_size(DiscoveryArchiveLoadArchive *archive, s32 index);
extern s32 archive_total_size(DiscoveryArchiveLoadArchive *archive);
extern void *arena_allocate_tracked(s32 size);
extern void *archive_member_data(DiscoveryArchiveLoadArchive *archive, s32 index);
extern void words_copy_block(void *dst, void *src, s32 size);
extern DiscoveryArchiveLoadArchive *arena_allocate_or_move_list0(DiscoveryArchiveLoadArchive *archive, s32 size);
extern DiscoveryArchiveLoadResource *model_load_register_textures(void *arg0);
extern void texture_cache_register_list(void *model);
extern void sprite_file_index(void *arg0, void *arg1);

/* Loads /field/HrsBin_Hakken.mll: copies entry 2 into its own allocation,
 * shrinks the archive by that size, relocates the copy and registers its
 * textures (menu_sprite_model), and builds resource tables for entries 0 and 1
 * (discovery_sprites_0, discovery_sprites_1). Released by discovery_archive_release. */
DiscoveryArchiveLoadArchive *discovery_archive_load(void) {
    DiscoveryArchiveLoadArchive *archive;
    void *copy;
    void *entry;
    s32 first_entry;
    s32 first;
    s32 end;

    archive = archive_load_whole(discovery_archive_load_path);
    discovery_archive = archive;

    /* entry 2 size and total archive size */
    first = archive_member_size(archive, 2);
    end = archive_total_size(discovery_archive);

    copy = arena_allocate_tracked(first);
    entry = archive_member_data(discovery_archive, 2);
    words_copy_block(copy, entry, first);

    /* drop the tail; assumes entry 2 is the last entry */
    discovery_archive = arena_allocate_or_move_list0(discovery_archive, end - first);

    menu_sprite_model = model_load_register_textures(copy);
    texture_cache_register_list(menu_sprite_model->owner_04->model_20);

    discovery_sprites_0 = arena_allocate_tracked(0x14);
    first_entry = (s32)archive_member_data(discovery_archive, 0);
    sprite_file_index(discovery_sprites_0, (void *)first_entry);

    discovery_sprites_1 = arena_allocate_tracked(0x14);
    entry = archive_member_data(discovery_archive, 1);
    sprite_file_index(discovery_sprites_1, entry);

    return discovery_archive;
}

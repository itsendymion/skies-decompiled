typedef signed int s32;

typedef struct Fn800C2F4CArchive {
    char pad_00[4];
    signed short count_04;
    char pad_06[2];
} Fn800C2F4CArchive;

typedef struct Fn800C2F4CResourceOwner {
    char pad_00[0x20];
    void *model_20;
} Fn800C2F4CResourceOwner;

typedef struct Fn800C2F4CResource {
    char pad_00[4];
    Fn800C2F4CResourceOwner *owner_04;
} Fn800C2F4CResource;

extern char lbl_802B13A0[];
extern void *discovery_sprites_1;
extern void *discovery_sprites_0;
extern Fn800C2F4CArchive *discovery_archive;
extern Fn800C2F4CResource *menu_sprite_model;

extern Fn800C2F4CArchive *archive_load_whole(char *path);
extern s32 archive_member_size(Fn800C2F4CArchive *archive, s32 index);
extern s32 archive_total_size(Fn800C2F4CArchive *archive);
extern void *arena_allocate_tracked(s32 size);
extern void *archive_member_data(Fn800C2F4CArchive *archive, s32 index);
extern void words_copy_block(void *dst, void *src, s32 size);
extern Fn800C2F4CArchive *arena_allocate_or_move_list0(Fn800C2F4CArchive *archive, s32 size);
extern Fn800C2F4CResource *model_load_register_textures(void *arg0);
extern void texture_cache_register_list(void *model);
extern void sprite_file_index(void *arg0, void *arg1);

/* Loads /field/HrsBin_Hakken.mll: copies entry 2 into its own allocation,
 * shrinks the archive by that size, relocates the copy and registers its
 * textures (menu_sprite_model), and builds resource tables for entries 0 and 1
 * (discovery_sprites_0, discovery_sprites_1). Released by discovery_archive_release. */
Fn800C2F4CArchive *discovery_archive_load(void) {
    Fn800C2F4CArchive *archive;
    void *copy;
    void *entry;
    s32 first_entry;
    s32 first;
    s32 end;

    archive = archive_load_whole(lbl_802B13A0);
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

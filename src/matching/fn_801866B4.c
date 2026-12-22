typedef signed int s32;

typedef struct MuralScreenLoadArchiveArchive {
    char pad_00[4];
    signed short count_04;
    char pad_06[2];
} MuralScreenLoadArchiveArchive;

typedef struct MuralScreenLoadArchiveResourceOwner {
    char pad_00[0x20];
    void *model_20;
} MuralScreenLoadArchiveResourceOwner;

typedef struct MuralScreenLoadArchiveResource {
    char pad_00[4];
    MuralScreenLoadArchiveResourceOwner *owner_04;
} MuralScreenLoadArchiveResource;

extern char mural_screen_load_archive_path[];
extern void *mural_sprites2;
extern void *mural_sprites;
extern MuralScreenLoadArchiveArchive *mural_archive;
extern MuralScreenLoadArchiveResource *mural_sprite_model;

extern MuralScreenLoadArchiveArchive *archive_load_whole(char *path);
extern s32 archive_member_size(MuralScreenLoadArchiveArchive *archive, s32 index);
extern s32 archive_total_size(MuralScreenLoadArchiveArchive *archive);
extern void *arena_allocate_tracked(s32 size);
extern void *archive_member_data(MuralScreenLoadArchiveArchive *archive, s32 index);
extern void words_copy_block(void *dst, void *src, s32 size);
extern MuralScreenLoadArchiveArchive *arena_allocate_or_move_list0(MuralScreenLoadArchiveArchive *archive, s32 size);
extern MuralScreenLoadArchiveResource *model_load_register_textures(void *arg0);
extern void texture_cache_register_list(void *model);
extern void sprite_file_index(void *arg0, void *arg1);

void mural_screen_load_archive(void) {
    MuralScreenLoadArchiveArchive *archive;
    void *copy;
    void *entry;
    s32 first_entry;
    s32 first;
    s32 end;

    archive = archive_load_whole(mural_screen_load_archive_path);
    mural_archive = archive;

    first = archive_member_size(archive, 2);
    end = archive_total_size(mural_archive);

    copy = arena_allocate_tracked(first);
    entry = archive_member_data(mural_archive, 2);
    words_copy_block(copy, entry, first);

    mural_archive = arena_allocate_or_move_list0(mural_archive, end - first);

    mural_sprite_model = model_load_register_textures(copy);
    texture_cache_register_list(mural_sprite_model->owner_04->model_20);

    mural_sprites = arena_allocate_tracked(0x14);
    first_entry = (s32)archive_member_data(mural_archive, 0);
    sprite_file_index(mural_sprites, (void *)first_entry);

    mural_sprites2 = arena_allocate_tracked(0x14);
    entry = archive_member_data(mural_archive, 1);
    sprite_file_index(mural_sprites2, entry);
}

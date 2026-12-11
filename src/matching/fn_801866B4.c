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

extern char lbl_802B44A8[];
extern void *lbl_803470D8;
extern void *lbl_803470DC;
extern MuralScreenLoadArchiveArchive *lbl_803470E0;
extern MuralScreenLoadArchiveResource *lbl_803470E4;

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

    archive = archive_load_whole(lbl_802B44A8);
    lbl_803470E0 = archive;

    first = archive_member_size(archive, 2);
    end = archive_total_size(lbl_803470E0);

    copy = arena_allocate_tracked(first);
    entry = archive_member_data(lbl_803470E0, 2);
    words_copy_block(copy, entry, first);

    lbl_803470E0 = arena_allocate_or_move_list0(lbl_803470E0, end - first);

    lbl_803470E4 = model_load_register_textures(copy);
    texture_cache_register_list(lbl_803470E4->owner_04->model_20);

    lbl_803470DC = arena_allocate_tracked(0x14);
    first_entry = (s32)archive_member_data(lbl_803470E0, 0);
    sprite_file_index(lbl_803470DC, (void *)first_entry);

    lbl_803470D8 = arena_allocate_tracked(0x14);
    entry = archive_member_data(lbl_803470E0, 1);
    sprite_file_index(lbl_803470D8, entry);
}

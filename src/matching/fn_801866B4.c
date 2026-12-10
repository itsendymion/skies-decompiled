typedef signed int s32;

typedef struct Fn801866B4Archive {
    char pad_00[4];
    signed short count_04;
    char pad_06[2];
} Fn801866B4Archive;

typedef struct Fn801866B4ResourceOwner {
    char pad_00[0x20];
    void *model_20;
} Fn801866B4ResourceOwner;

typedef struct Fn801866B4Resource {
    char pad_00[4];
    Fn801866B4ResourceOwner *owner_04;
} Fn801866B4Resource;

extern char lbl_802B44A8[];
extern void *lbl_803470D8;
extern void *lbl_803470DC;
extern Fn801866B4Archive *lbl_803470E0;
extern Fn801866B4Resource *lbl_803470E4;

extern Fn801866B4Archive *archive_load_whole(char *path);
extern s32 archive_member_size(Fn801866B4Archive *archive, s32 index);
extern s32 archive_total_size(Fn801866B4Archive *archive);
extern void *arena_allocate_tracked(s32 size);
extern void *archive_member_data(Fn801866B4Archive *archive, s32 index);
extern void words_copy_block(void *dst, void *src, s32 size);
extern Fn801866B4Archive *arena_allocate_or_move_list0(Fn801866B4Archive *archive, s32 size);
extern Fn801866B4Resource *model_load_register_textures(void *arg0);
extern void texture_cache_register_list(void *model);
extern void sprite_file_index(void *arg0, void *arg1);

void mural_screen_load_archive(void) {
    Fn801866B4Archive *archive;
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

typedef signed int s32;

typedef struct FieldMenuLoadArchiveResourceOwner {
    char pad_00[0x20];
    void *model_20;
} FieldMenuLoadArchiveResourceOwner;

typedef struct FieldMenuLoadArchiveResource {
    char pad_00[4];
    FieldMenuLoadArchiveResourceOwner *owner_04;
} FieldMenuLoadArchiveResource;

extern void *field_menu_archive_request;
extern void *field_menu_archive;
extern void *field_menu_sprites0;
extern void *field_menu_sprites;
extern void *field_menu_sprites2;
extern void *field_menu_sprites3;
extern FieldMenuLoadArchiveResource *field_menu_status_model;

extern void *file_request_take_result(void *owner);
extern s32 archive_member_size(void *archive, s32 index);
extern s32 archive_total_size(void *archive);
extern void *arena_allocate_tracked(s32 size);
extern void *archive_member_data(void *archive, s32 index);
extern void words_copy_block(void *dst, void *src, s32 size);
extern void *arena_allocate_or_move_list0(void *archive, s32 size);
extern FieldMenuLoadArchiveResource *model_load_register_textures(void *data);
extern void texture_cache_register_list(void *model);
extern void sprite_file_index(void *arg0, void *arg1);

void field_menu_load_archive(void) {
    void *archive;
    void *copy;
    void *entry;
    s32 first_entry;
    s32 first;
    s32 end;

    archive = file_request_take_result(field_menu_archive_request);
    field_menu_archive = archive;

    first = archive_member_size(archive, 4);
    end = archive_total_size(field_menu_archive);

    copy = arena_allocate_tracked(first);
    entry = archive_member_data(field_menu_archive, 4);
    words_copy_block(copy, entry, first);

    field_menu_archive = arena_allocate_or_move_list0(field_menu_archive, end - first);

    field_menu_status_model = model_load_register_textures(copy);
    texture_cache_register_list(field_menu_status_model->owner_04->model_20);

    field_menu_sprites0 = arena_allocate_tracked(0x14);
    first_entry = (s32)archive_member_data(field_menu_archive, 0);
    sprite_file_index(field_menu_sprites0, (void *)first_entry);

    field_menu_sprites = arena_allocate_tracked(0x14);
    entry = archive_member_data(field_menu_archive, 1);
    sprite_file_index(field_menu_sprites, entry);

    field_menu_sprites2 = arena_allocate_tracked(0x14);
    entry = archive_member_data(field_menu_archive, 2);
    sprite_file_index(field_menu_sprites2, entry);

    field_menu_sprites3 = arena_allocate_tracked(0x14);
    entry = archive_member_data(field_menu_archive, 3);
    sprite_file_index(field_menu_sprites3, entry);
}

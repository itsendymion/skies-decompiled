typedef unsigned char u8;

extern void *field_menu_sprites0;
extern void *field_menu_sprites;
extern void *field_menu_sprites2;
extern void *field_menu_sprites3;
extern void *field_menu_archive;
extern u8 *field_menu_status_model;

extern void sprite_file_release_table(void *resource);
extern void arena_free_list0_clone(void *resource);
extern void texture_cache_release_list(void *resource, int mode);

void field_menu_release_archive(void)
{
    if (field_menu_sprites0 != 0) {
        sprite_file_release_table(field_menu_sprites0);
        arena_free_list0_clone(field_menu_sprites0);
        field_menu_sprites0 = 0;
    }

    if (field_menu_sprites != 0) {
        sprite_file_release_table(field_menu_sprites);
        arena_free_list0_clone(field_menu_sprites);
        field_menu_sprites = 0;
    }

    if (field_menu_sprites2 != 0) {
        sprite_file_release_table(field_menu_sprites2);
        arena_free_list0_clone(field_menu_sprites2);
        field_menu_sprites2 = 0;
    }

    if (field_menu_sprites3 != 0) {
        sprite_file_release_table(field_menu_sprites3);
        arena_free_list0_clone(field_menu_sprites3);
        field_menu_sprites3 = 0;
    }

    if (field_menu_status_model != 0) {
        texture_cache_release_list(*(void **)(*(u8 **)(field_menu_status_model + 4) + 0x20), 1);
        arena_free_list0_clone(field_menu_status_model);
        field_menu_status_model = 0;
    }

    if (field_menu_archive != 0) {
        arena_free_list0_clone(field_menu_archive);
        field_menu_archive = 0;
    }
}

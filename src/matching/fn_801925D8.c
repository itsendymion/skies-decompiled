typedef unsigned char u8;

extern void *field_menu_sprites0;
extern void *lbl_803470EC;
extern void *field_menu_sprites2;
extern void *field_menu_sprites3;
extern void *lbl_803470F8;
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

    if (lbl_803470EC != 0) {
        sprite_file_release_table(lbl_803470EC);
        arena_free_list0_clone(lbl_803470EC);
        lbl_803470EC = 0;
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

    if (lbl_803470F8 != 0) {
        arena_free_list0_clone(lbl_803470F8);
        lbl_803470F8 = 0;
    }
}

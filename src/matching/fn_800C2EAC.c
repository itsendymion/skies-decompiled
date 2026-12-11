typedef struct DiscoveryArchiveReleaseInner {
    char pad_00[0x20];
    void *value_20;
} DiscoveryArchiveReleaseInner;

typedef struct DiscoveryArchiveReleaseObject {
    char pad_00[4];
    DiscoveryArchiveReleaseInner *inner_04;
} DiscoveryArchiveReleaseObject;

extern void *discovery_sprites_0;
extern void *discovery_sprites_1;
extern DiscoveryArchiveReleaseObject *menu_sprite_model;
extern void *discovery_archive;
extern void sprite_file_release_table(void *object);
extern void texture_cache_release_list(void *value, int mode);
extern void arena_free_list0_clone(void *object);

void discovery_archive_release(void)
{
    if (discovery_sprites_0 != 0) {
        sprite_file_release_table(discovery_sprites_0);
    }
    if (discovery_sprites_1 != 0) {
        sprite_file_release_table(discovery_sprites_1);
    }
    if (menu_sprite_model != 0) {
        texture_cache_release_list(menu_sprite_model->inner_04->value_20, 1);
        arena_free_list0_clone(menu_sprite_model);
        menu_sprite_model = 0;
    }
    if (discovery_archive != 0) {
        arena_free_list0_clone(discovery_archive);
        discovery_archive = 0;
    }
}

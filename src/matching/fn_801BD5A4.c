typedef int s32;

typedef struct WantedListReleaseResourcesInner {
    char pad_0[0x20];
    void *field_20;
} WantedListReleaseResourcesInner;

typedef struct WantedListReleaseResourcesOuter {
    char pad_0[4];
    WantedListReleaseResourcesInner *field_4;
} WantedListReleaseResourcesOuter;

extern void *wanted_list_sprites2;
extern void *wanted_list_sprites;
extern void *wanted_list_archive;
extern WantedListReleaseResourcesOuter *wanted_list_sprite_model;

void sprite_file_release_table(void *arg0);
void arena_free_list0_clone(void *arg0);
void texture_cache_release_list(void *arg0, s32 arg1);

/* Wanted-list teardown: releases the two entry wrappers, the loaded model
 * resource and the trimmed archive loaded by wanted_list_load_archive.
 */
void wanted_list_release_resources(void) {
    if (wanted_list_sprites2 != 0) {
        sprite_file_release_table(wanted_list_sprites2);
        arena_free_list0_clone(wanted_list_sprites2);
        wanted_list_sprites2 = 0;
    }

    if (wanted_list_sprites != 0) {
        sprite_file_release_table(wanted_list_sprites);
        arena_free_list0_clone(wanted_list_sprites);
        wanted_list_sprites = 0;
    }

    if (wanted_list_sprite_model != 0) {
        texture_cache_release_list(wanted_list_sprite_model->field_4->field_20, 0);
        arena_free_list0_clone(wanted_list_sprite_model);
        wanted_list_sprite_model = 0;
    }

    if (wanted_list_archive != 0) {
        arena_free_list0_clone(wanted_list_archive);
        wanted_list_archive = 0;
    }
}

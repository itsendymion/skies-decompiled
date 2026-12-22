typedef int s32;

typedef struct MuralScreenReleaseResourcesInner {
    char pad_0[0x20];
    void *field_20;
} MuralScreenReleaseResourcesInner;

typedef struct MuralScreenReleaseResourcesOuter {
    char pad_0[4];
    MuralScreenReleaseResourcesInner *field_4;
} MuralScreenReleaseResourcesOuter;

extern void *mural_sprites2;
extern void *mural_sprites;
extern void *mural_archive;
extern MuralScreenReleaseResourcesOuter *mural_sprite_model;

void sprite_file_release_table(void *arg0);
void arena_free_list0_clone(void *arg0);
void texture_cache_release_list(void *arg0, s32 arg1);

void mural_screen_release_resources(void) {
    if (mural_sprites != 0) {
        sprite_file_release_table(mural_sprites);
        arena_free_list0_clone(mural_sprites);
        mural_sprites = 0;
    }

    if (mural_sprites2 != 0) {
        sprite_file_release_table(mural_sprites2);
        arena_free_list0_clone(mural_sprites2);
        mural_sprites2 = 0;
    }

    if (mural_sprite_model != 0) {
        texture_cache_release_list(mural_sprite_model->field_4->field_20, 0);
        arena_free_list0_clone(mural_sprite_model);
        mural_sprite_model = 0;
    }

    if (mural_archive != 0) {
        arena_free_list0_clone(mural_archive);
        mural_archive = 0;
    }
}

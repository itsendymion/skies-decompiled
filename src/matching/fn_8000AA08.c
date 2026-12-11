typedef struct BattlePortraitReleaseModelResource {
    char pad_0[0x20];
    void *model_20;
} BattlePortraitReleaseModelResource;

typedef struct BattlePortraitReleaseModelHandle {
    char pad_0[4];
    BattlePortraitReleaseModelResource *resource_4;
} BattlePortraitReleaseModelHandle;

extern BattlePortraitReleaseModelHandle *portrait_model_file;
extern char battle_portrait_textures;

extern void texture_slot_manager_destroy(void *manager);
extern void texture_cache_release_list(void *model, int mode);
extern void arena_free_list0_clone(void *handle);

void battle_portrait_release_model(void) {
    texture_slot_manager_destroy(&battle_portrait_textures);

    if (portrait_model_file != 0) {
        texture_cache_release_list(portrait_model_file->resource_4->model_20, 1);
        arena_free_list0_clone(portrait_model_file);
        portrait_model_file = 0;
    }
}

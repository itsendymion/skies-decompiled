typedef struct BattlePortraitLoadModelResourceOwner {
    char pad_00[0x20];
    void *model_20;
} BattlePortraitLoadModelResourceOwner;

typedef struct BattlePortraitLoadModelResourceHandle {
    char pad_00[4];
    BattlePortraitLoadModelResourceOwner *owner_04;
} BattlePortraitLoadModelResourceHandle;

extern BattlePortraitLoadModelResourceHandle *portrait_model_file;
extern char battle_portrait_textures;

extern BattlePortraitLoadModelResourceHandle *model_load_from_aram_cache(int kind);
extern void texture_cache_register_list(void *model);
extern int texture_slot_manager_create(void *manager, int count);

void battle_portrait_load_model(void) {
    BattlePortraitLoadModelResourceHandle *handle = model_load_from_aram_cache(4);

    portrait_model_file = handle;
    texture_cache_register_list(handle->owner_04->model_20);
    texture_slot_manager_create(&battle_portrait_textures, 1);
}

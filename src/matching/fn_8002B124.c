typedef struct BattleSharedModelLoadModel {
    char pad_00[0x20];
    void *model_20;
} BattleSharedModelLoadModel;

typedef struct BattleSharedModelLoadResourceOwner {
    char pad_00[4];
    BattleSharedModelLoadModel *model_04;
} BattleSharedModelLoadResourceOwner;

typedef struct BattleSharedModelLoadResource {
    char pad_00[8];
    BattleSharedModelLoadResourceOwner *owner_08;
} BattleSharedModelLoadResource;

typedef struct BattleSharedModelLoadState {
    char pad_00[0x40c];
    void *handle_40c;
} BattleSharedModelLoadState;

extern BattleSharedModelLoadState battle_stage_files;
extern void *status_window_textures;
extern void *battle_status_windows[12];
extern char battle_shared_model_directory[];
extern char battle_shared_model_name[];

extern void battle_resource_node_find_or_load_empty(void *path, void *name, BattleSharedModelLoadResource **resource);
extern void battle_resource_node_from_memory(void *path, void *name, BattleSharedModelLoadResource **resource,
                        BattleSharedModelLoadResource *handle);
extern void arena_move_to_list(int mode, BattleSharedModelLoadResource *handle);
extern void texture_cache_register_list(void *model);

void battle_shared_model_load(void) {
    BattleSharedModelLoadResource *resource;
    BattleSharedModelLoadResource *handle;
    void *model;
    int index;

    handle = battle_stage_files.handle_40c;
    if (handle == 0) {
        battle_resource_node_find_or_load_empty(battle_shared_model_directory, battle_shared_model_name, &resource);
    } else {
        arena_move_to_list(0, handle);
        battle_resource_node_from_memory(battle_shared_model_directory, battle_shared_model_name, &resource,
                    handle);
        battle_stage_files.handle_40c = 0;
    }

    model = resource->owner_08->model_04->model_20;
    status_window_textures = model;
    texture_cache_register_list(model);
    for (index = 0; index < 12; index++) {
        battle_status_windows[index] = 0;
    }
    return;
}

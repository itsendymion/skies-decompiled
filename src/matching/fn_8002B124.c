typedef struct Fn8002B124Model {
    char pad_00[0x20];
    void *model_20;
} Fn8002B124Model;

typedef struct Fn8002B124ResourceOwner {
    char pad_00[4];
    Fn8002B124Model *model_04;
} Fn8002B124ResourceOwner;

typedef struct Fn8002B124Resource {
    char pad_00[8];
    Fn8002B124ResourceOwner *owner_08;
} Fn8002B124Resource;

typedef struct Fn8002B124State {
    char pad_00[0x40c];
    void *handle_40c;
} Fn8002B124State;

extern Fn8002B124State battle_stage_files;
extern void *lbl_80346BB0;
extern void *battle_status_windows[12];
extern char battle_shared_model_directory[];
extern char battle_shared_model_name[];

extern void battle_resource_node_find_or_load_empty(void *path, void *name, Fn8002B124Resource **resource);
extern void battle_resource_node_from_memory(void *path, void *name, Fn8002B124Resource **resource,
                        Fn8002B124Resource *handle);
extern void arena_move_to_list(int mode, Fn8002B124Resource *handle);
extern void texture_cache_register_list(void *model);

void battle_shared_model_load(void) {
    Fn8002B124Resource *resource;
    Fn8002B124Resource *handle;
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
    lbl_80346BB0 = model;
    texture_cache_register_list(model);
    for (index = 0; index < 12; index++) {
        battle_status_windows[index] = 0;
    }
    return;
}

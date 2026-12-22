typedef struct ResourceModel {
    unsigned char pad_00[0x20];
    void *model_20;
} ResourceModel;

typedef struct Resource {
    unsigned char pad_00[4];
    ResourceModel *owner_04;
} Resource;

extern char ship_shared_model_file[];
extern Resource *ship_gauge_texture_file;
extern Resource *ship_battle_model;
extern void *ship_gauge_texture_list;
extern void *ship_gauge_textures;
extern void *ship_display_slots[8];

extern Resource *model_load_with_textures(char *name);
extern void texture_cache_register_list(void *model);

void ship_shared_model_load(void) {
    Resource *resource = model_load_with_textures(ship_shared_model_file);
    void *model;

    ship_gauge_texture_file = resource;
    ship_battle_model = resource;

    model = resource->owner_04->model_20;
    ship_gauge_texture_list = model;
    ship_gauge_textures = model;
    texture_cache_register_list(model);

    ship_display_slots[0] = 0;
    ship_display_slots[1] = 0;
    ship_display_slots[2] = 0;
    ship_display_slots[3] = 0;
    ship_display_slots[4] = 0;
    ship_display_slots[5] = 0;
    ship_display_slots[6] = 0;
    ship_display_slots[7] = 0;
}

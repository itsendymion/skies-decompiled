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
extern Resource *lbl_8034702C;
extern void *ship_gauge_texture_list;
extern void *lbl_80347034;
extern void *ship_display_slots[8];

extern Resource *model_load_with_textures(char *name);
extern void texture_cache_register_list(void *model);

void ship_shared_model_load(void) {
    Resource *resource = model_load_with_textures(ship_shared_model_file);
    void *model;

    ship_gauge_texture_file = resource;
    lbl_8034702C = resource;

    model = resource->owner_04->model_20;
    ship_gauge_texture_list = model;
    lbl_80347034 = model;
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

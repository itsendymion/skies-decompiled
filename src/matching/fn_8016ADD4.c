typedef struct Fn8016ADD4Model {
    unsigned char pad_00[0x20];
    void *model_20;
} Fn8016ADD4Model;

typedef struct Fn8016ADD4Resource {
    unsigned char pad_00[4];
    Fn8016ADD4Model *owner_04;
} Fn8016ADD4Resource;

extern const char lbl_802B4360[];

extern Fn8016ADD4Resource *resource_slot0;
extern Fn8016ADD4Resource *resource_slot1;
extern Fn8016ADD4Resource *resource_slot2;
extern Fn8016ADD4Resource *resource_slot3;

extern Fn8016ADD4Resource *model_load_with_textures(char *name);
extern void texture_cache_register_list(void *model);
extern int fn_8025CB24(char *destination, const char *format, ...);

void resource_slot_load_model(signed char mode) {
    char name[0x20];

    fn_8025CB24(name, lbl_802B4360, (mode == 3) ? 2 : mode);

    switch (mode) {
    case 0:
        resource_slot0 = model_load_with_textures(name);
        texture_cache_register_list(resource_slot0->owner_04->model_20);
        break;
    case 1:
        resource_slot1 = model_load_with_textures(name);
        texture_cache_register_list(resource_slot1->owner_04->model_20);
        break;
    case 2:
        resource_slot2 = model_load_with_textures(name);
        texture_cache_register_list(resource_slot2->owner_04->model_20);
        break;
    case 3:
        resource_slot3 = model_load_with_textures(name);
        texture_cache_register_list(resource_slot3->owner_04->model_20);
        break;
    }
}

typedef unsigned int u32;

typedef struct Fn801D66D4InitData {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
} Fn801D66D4InitData;

typedef struct Fn801D66D4Holder {
    unsigned char pad_00[0x20];
    void *resource_20;
} Fn801D66D4Holder;

typedef struct Fn801D66D4Owner {
    unsigned char pad_00[4];
    Fn801D66D4Holder *holder_04;
} Fn801D66D4Owner;

extern Fn801D66D4InitData lbl_802C4478;
extern Fn801D66D4Owner *model_load_with_textures(Fn801D66D4InitData *init);
extern Fn801D66D4Owner *menu_sprite_model;
extern void texture_cache_register_list(void *resource);

void menu_sprite_model_load(void) {
    Fn801D66D4InitData init;
    Fn801D66D4InitData *init_ptr = &init;

    *init_ptr = lbl_802C4478;
    menu_sprite_model = model_load_with_textures(init_ptr);
    texture_cache_register_list(menu_sprite_model->holder_04->resource_20);
}

typedef unsigned int u32;

typedef struct MenuSpriteModelLoadInitData {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
} MenuSpriteModelLoadInitData;

typedef struct MenuSpriteModelLoadHolder {
    unsigned char pad_00[0x20];
    void *resource_20;
} MenuSpriteModelLoadHolder;

typedef struct MenuSpriteModelLoadOwner {
    unsigned char pad_00[4];
    MenuSpriteModelLoadHolder *holder_04;
} MenuSpriteModelLoadOwner;

extern MenuSpriteModelLoadInitData menu_sprite_model_path;
extern MenuSpriteModelLoadOwner *model_load_with_textures(MenuSpriteModelLoadInitData *init);
extern MenuSpriteModelLoadOwner *menu_sprite_model;
extern void texture_cache_register_list(void *resource);

void menu_sprite_model_load(void) {
    MenuSpriteModelLoadInitData init;
    MenuSpriteModelLoadInitData *init_ptr = &init;

    *init_ptr = menu_sprite_model_path;
    menu_sprite_model = model_load_with_textures(init_ptr);
    texture_cache_register_list(menu_sprite_model->holder_04->resource_20);
}

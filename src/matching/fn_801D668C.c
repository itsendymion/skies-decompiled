typedef struct Inner801D668C {
    char pad_00[0x20];
    void *value_20;
} Inner801D668C;

typedef struct Object801D668C {
    char pad_00[4];
    Inner801D668C *inner_04;
} Object801D668C;

extern Object801D668C *menu_sprite_model;
extern void texture_cache_release_list(void *value, int mode);
extern void arena_free_list0_clone(Object801D668C *object);

void menu_sprite_model_release(void) {
    if (menu_sprite_model != 0) {
        texture_cache_release_list(menu_sprite_model->inner_04->value_20, 1);
        arena_free_list0_clone(menu_sprite_model);
        menu_sprite_model = 0;
    }
}

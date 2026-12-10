typedef unsigned char u8;

typedef struct Fn801D67DCNested {
    u8 pad_00[0x20];
    void *resource_20;
} Fn801D67DCNested;

typedef struct Fn801D67DCOwner {
    u8 pad_00[4];
    Fn801D67DCNested *nested_04;
} Fn801D67DCOwner;

extern Fn801D67DCOwner *battle_menu_sprite_model;
extern Fn801D67DCOwner *party_window_sprite_model;
extern void *lbl_80347628;
extern void *lbl_8034762C;

extern Fn801D67DCOwner *model_load_from_aram_cache(int index);
extern void texture_cache_register_list(void *resource);
extern void *arena_allocate_tracked(int size);
extern void sprite_file_index_from_aram(void *state, int index);

void battle_sprites_load(void) {
    battle_menu_sprite_model = model_load_from_aram_cache(0);
    texture_cache_register_list(battle_menu_sprite_model->nested_04->resource_20);

    lbl_80347628 = arena_allocate_tracked(0x14);
    sprite_file_index_from_aram(lbl_80347628, 1);

    lbl_8034762C = arena_allocate_tracked(0x14);
    sprite_file_index_from_aram(lbl_8034762C, 2);

    party_window_sprite_model = model_load_from_aram_cache(3);
    texture_cache_register_list(party_window_sprite_model->nested_04->resource_20);
}

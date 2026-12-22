typedef unsigned char u8;

typedef struct BattleSpritesLoadNested {
    u8 pad_00[0x20];
    void *resource_20;
} BattleSpritesLoadNested;

typedef struct BattleSpritesLoadOwner {
    u8 pad_00[4];
    BattleSpritesLoadNested *nested_04;
} BattleSpritesLoadOwner;

extern BattleSpritesLoadOwner *battle_menu_sprite_model;
extern BattleSpritesLoadOwner *party_window_sprite_model;
extern void *battle_menu_sprites;
extern void *party_window_sprites;

extern BattleSpritesLoadOwner *model_load_from_aram_cache(int index);
extern void texture_cache_register_list(void *resource);
extern void *arena_allocate_tracked(int size);
extern void sprite_file_index_from_aram(void *state, int index);

void battle_sprites_load(void) {
    battle_menu_sprite_model = model_load_from_aram_cache(0);
    texture_cache_register_list(battle_menu_sprite_model->nested_04->resource_20);

    battle_menu_sprites = arena_allocate_tracked(0x14);
    sprite_file_index_from_aram(battle_menu_sprites, 1);

    party_window_sprites = arena_allocate_tracked(0x14);
    sprite_file_index_from_aram(party_window_sprites, 2);

    party_window_sprite_model = model_load_from_aram_cache(3);
    texture_cache_register_list(party_window_sprite_model->nested_04->resource_20);
}

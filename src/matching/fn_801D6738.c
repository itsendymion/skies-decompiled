typedef unsigned char u8;

typedef struct BattleSpritesReleaseNested {
    u8 pad_00[0x20];
    void *resource_20;
} BattleSpritesReleaseNested;

typedef struct BattleSpritesReleaseOwner {
    u8 pad_00[4];
    BattleSpritesReleaseNested *nested_04;
} BattleSpritesReleaseOwner;

extern BattleSpritesReleaseOwner *battle_menu_sprite_model;
extern BattleSpritesReleaseOwner *party_window_sprite_model;
extern void *battle_menu_sprites;
extern void *party_window_sprites;

extern void texture_cache_release_list(void *resource, int mode);
extern void arena_free_list0_clone(void *resource);
extern void sprite_file_release(void *state);

void battle_sprites_release(void) {
    if (battle_menu_sprite_model != 0) {
        texture_cache_release_list(battle_menu_sprite_model->nested_04->resource_20, 1);
        arena_free_list0_clone(battle_menu_sprite_model);
        battle_menu_sprite_model = 0;
    }
    if (battle_menu_sprites != 0) {
        sprite_file_release(battle_menu_sprites);
        battle_menu_sprites = 0;
    }
    if (party_window_sprites != 0) {
        sprite_file_release(party_window_sprites);
        party_window_sprites = 0;
    }
    if (party_window_sprite_model != 0) {
        texture_cache_release_list(party_window_sprite_model->nested_04->resource_20, 1);
        arena_free_list0_clone(party_window_sprite_model);
        party_window_sprite_model = 0;
    }
}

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
extern void *lbl_80347628;
extern void *lbl_8034762C;

extern void texture_cache_release_list(void *resource, int mode);
extern void arena_free_list0_clone(void *resource);
extern void sprite_file_release(void *state);

void battle_sprites_release(void) {
    if (battle_menu_sprite_model != 0) {
        texture_cache_release_list(battle_menu_sprite_model->nested_04->resource_20, 1);
        arena_free_list0_clone(battle_menu_sprite_model);
        battle_menu_sprite_model = 0;
    }
    if (lbl_80347628 != 0) {
        sprite_file_release(lbl_80347628);
        lbl_80347628 = 0;
    }
    if (lbl_8034762C != 0) {
        sprite_file_release(lbl_8034762C);
        lbl_8034762C = 0;
    }
    if (party_window_sprite_model != 0) {
        texture_cache_release_list(party_window_sprite_model->nested_04->resource_20, 1);
        arena_free_list0_clone(party_window_sprite_model);
        party_window_sprite_model = 0;
    }
}

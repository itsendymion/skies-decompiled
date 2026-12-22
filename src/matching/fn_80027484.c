typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct TitleTextRebuildForModeText {
    u8 pad_00[0x14];
    f32 value_14;
    f32 value_18;
} TitleTextRebuildForModeText;

extern void *battle_menu_sprites;
extern const f32 lbl_80348340;
extern const f32 lbl_80348360;
extern const f32 lbl_803483B0;
extern const f32 lbl_803483D0;
extern const f32 lbl_80348408;

extern void sprite_arena_release(void *allocation);
extern void *sprite_copy_draw_context_head(void *resource);
extern TitleTextRebuildForModeText *sprite_file_find_group(void *table, u32 index);
extern void sprite_group_emit_battle_menu(void *text, u32 arg1, u32 arg2, f32 x, f32 y, f32 width, f32 height);
extern void title_text_radial_layout(TitleTextRebuildForModeText **texts, s32 count, f32 *offsets);

void title_text_rebuild_for_mode(TitleTextRebuildForModeText **texts, s32 count, s32 mode) {
    f32 offsets[8];
    s32 i;

    switch (mode) {
    case 0:
    case 3:
        break;
    case 1:
        for (i = 0; i < count; i++) {
            sprite_arena_release(texts[i]);
            texts[i] = 0;
            texts[i] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x13));
        }
        title_text_radial_layout(texts, count, offsets);
        for (i = 0; i < 7; i++) {
            sprite_group_emit_battle_menu(texts[i], 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, lbl_80348340, lbl_80348360, lbl_80348360);
        }
        sprite_group_emit_battle_menu(texts[20], 0, 0, lbl_80348408, lbl_80348340, lbl_80348360, lbl_80348360);
        sprite_group_emit_battle_menu(texts[21], 0, 0, lbl_80348408, lbl_80348340, lbl_80348360, lbl_80348360);
        sprite_group_emit_battle_menu(texts[19], 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, lbl_80348340, lbl_80348360, lbl_80348360);
        sprite_group_emit_battle_menu(texts[18], 0, 0, lbl_803483D0 * (f32)(i + 1) + lbl_803483B0, lbl_80348340, lbl_80348360, lbl_80348360);
    break;
    case 2:
        for (i = 0; i < count; i++) {
            sprite_arena_release(texts[i]);
            texts[i] = 0;
            texts[i] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x14));
        }
        title_text_radial_layout(texts, count, offsets);
        for (i = 0; i < 7; i++) {
            sprite_group_emit_battle_menu(texts[i], 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, lbl_80348340, lbl_80348360, lbl_80348360);
        }
        sprite_group_emit_battle_menu(texts[20], 0, 0, lbl_80348408, lbl_80348340, lbl_80348360, lbl_80348360);
        sprite_group_emit_battle_menu(texts[21], 0, 0, lbl_80348408, lbl_80348340, lbl_80348360, lbl_80348360);
        sprite_group_emit_battle_menu(texts[19], 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, lbl_80348340, lbl_80348360, lbl_80348360);
        sprite_group_emit_battle_menu(texts[18], 0, 0, lbl_803483D0 * (f32)(i + 1) + lbl_803483B0, lbl_80348340, lbl_80348360, lbl_80348360);
    break;
    }
}

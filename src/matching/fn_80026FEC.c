typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

#pragma fp_contract on

typedef struct TitleTextStepText {
    u8 pad_00[0x14];
    f32 value_14;
    f32 value_18;
} TitleTextStepText;

typedef struct TitleTextStepEntry {
    s8 *flags_00;
    s8 count_04;
} TitleTextStepEntry;

typedef struct TitleTextStepMenu {
    TitleTextStepEntry *entry_00;
} TitleTextStepMenu;

typedef struct TitleTextStepScreen {
    u8 pad_00[0x24];
    TitleTextStepMenu *menu_24;
    TitleTextStepText **texts_28;
} TitleTextStepScreen;

extern void *battle_menu_sprites;
extern s32 battle_title_text_frames;
extern f32 battle_title_text_fade;
extern f32 battle_title_text_layout[7];
extern const f32 lbl_80348340;
extern const f32 lbl_80348360;
extern const f32 lbl_80348368;
extern const f32 lbl_803483B0;
extern const f32 lbl_803483D0;
extern const f32 lbl_80348408;
extern const f32 lbl_8034844C;

extern void sprite_arena_release(void *allocation);
extern void *sprite_copy_draw_context_head(void *resource);
extern TitleTextStepText *sprite_file_find_group(void *table, u32 index);
extern void sprite_group_emit_battle_menu(void *text, u32 arg1, u32 arg2, f32 x, f32 y, f32 width, f32 height);
extern void title_text_radial_layout(TitleTextStepText **texts, s32 count, f32 *offsets);
extern u8 *sound_effect_play(s32 priority, s8 index, s8 variant);

s32 title_text_step(TitleTextStepScreen *screen, s32 *state)
{
    s32 result = 0;
    s32 i;
    TitleTextStepText *text;

    switch (*state) {
    case 0:
        battle_title_text_frames = 0;
        for (i = 0; i < 7; i++) {
            sprite_arena_release(screen->texts_28[i]);
        }
        screen->texts_28[0] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x0D));
        screen->texts_28[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x0F));
        screen->texts_28[2] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x11));
        screen->texts_28[3] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x0B));
        screen->texts_28[4] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x0C));
        screen->texts_28[5] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x0E));
        screen->texts_28[6] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x10));
        battle_title_text_fade = lbl_80348340;
        *state = 1;
        break;
    case 1:
        sprite_arena_release(screen->texts_28[6]);
        screen->texts_28[6] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x13));
        *state = 2;
        battle_title_text_fade += lbl_8034844C;
        break;
    case 2:
        sprite_arena_release(screen->texts_28[6]);
        screen->texts_28[6] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x14));
        battle_title_text_frames++;
        if (battle_title_text_frames > 10) {
            *state = 4;
        } else {
            *state = 3;
        }
        battle_title_text_fade += lbl_8034844C;
        break;
    case 3:
        sprite_arena_release(screen->texts_28[6]);
        screen->texts_28[6] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x08));
        screen->texts_28[6]->value_14 = sprite_file_find_group(battle_menu_sprites, 0x10)->value_14;
        screen->texts_28[6]->value_18 = sprite_file_find_group(battle_menu_sprites, 0x10)->value_18;
        *state = 1;
        battle_title_text_fade += lbl_8034844C;
        break;
    case 4:
        sound_effect_play(0, 7, 0x35);
        sprite_arena_release(screen->texts_28[6]);
        screen->texts_28[6] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x12));
        sprite_arena_release(screen->texts_28[13]);
        screen->texts_28[13] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x39));
        result = 1;
        battle_title_text_fade += lbl_8034844C;
        break;
    default:
        result = 1;
        break;
    }

    title_text_radial_layout(screen->texts_28, screen->menu_24->entry_00->count_04, battle_title_text_layout);
    for (i = 0; i < 7; i++) {
        text = screen->texts_28[i];
        if (screen->menu_24->entry_00->flags_00[i] == 0) {
            sprite_group_emit_battle_menu(text, 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, battle_title_text_layout[i], lbl_80348368, lbl_80348360);
        } else {
            sprite_group_emit_battle_menu(text, 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, battle_title_text_layout[i], lbl_80348360, lbl_80348360);
        }
    }
    sprite_group_emit_battle_menu(screen->texts_28[20], 0, 0, lbl_80348408, lbl_80348340, lbl_80348360, lbl_80348360);
    sprite_group_emit_battle_menu(screen->texts_28[21], 0, 0, lbl_80348408, lbl_80348340, lbl_80348360, lbl_80348360);
    sprite_group_emit_battle_menu(screen->texts_28[19], 0, 0, lbl_803483D0 * (f32)i + lbl_803483B0, lbl_80348340, lbl_80348360, lbl_80348360);
    sprite_group_emit_battle_menu(screen->texts_28[18], 0, 0, lbl_803483D0 * (f32)(i + 1) + lbl_803483B0, lbl_80348340, lbl_80348360, lbl_80348360);
    return result;
}

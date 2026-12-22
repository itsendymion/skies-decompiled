typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef float f32;

typedef struct BattleMenuIconTaskSprite {
    u8 pad_00[0x14];
    f32 x_14;
} BattleMenuIconTaskSprite;

typedef struct BattleMenuIconTaskMenu {
    u8 pad_00;
    s8 selected_01;
    s8 enabled_02;
} BattleMenuIconTaskMenu;

typedef struct BattleMenuIconTaskState {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state;
    u8 pad_1A[0x6];
    f32 depth_20;
    BattleMenuIconTaskMenu **menu_24;
    BattleMenuIconTaskSprite **sprites;
} BattleMenuIconTaskState;

extern void *battle_menu_sprites;
extern f32 battle_menu_icon_blink;
extern s8 battle_menu_icon_blink_direction;

BattleMenuIconTaskSprite *sprite_file_find_group(void *table, s32 index);
BattleMenuIconTaskSprite *sprite_copy_draw_context_head(BattleMenuIconTaskSprite *source);
void sprite_arena_release(BattleMenuIconTaskSprite *sprite);
void sprite_group_emit_battle_menu(BattleMenuIconTaskSprite *sprite, s32 arg5, s32 arg6, f32 depth, f32 arg2, f32 scale, f32 alpha);
void *arena_allocate_tracked(s32 size);

void battle_menu_icon_task(BattleMenuIconTaskState *state) {
    BattleMenuIconTaskSprite *resource;
    f32 y;
    s32 i;
    s8 bits;
    s8 selected;
    f32 scale;

    switch (state->state) {
    case 0:
    case 0xFE:
        battle_menu_icon_blink_direction = 1;
        battle_menu_icon_blink = 0.0f;
        state->sprites = arena_allocate_tracked(0x38);

        resource = sprite_file_find_group(battle_menu_sprites, 0x5F);
        state->sprites[0] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x60);
        state->sprites[1] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x62);
        state->sprites[3] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x63);
        state->sprites[4] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x61);
        state->sprites[2] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x64);
        state->sprites[5] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x65);
        state->sprites[6] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x60);
        state->sprites[7] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x62);
        state->sprites[9] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x63);
        state->sprites[10] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x61);
        state->sprites[8] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x64);
        state->sprites[11] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x65);
        state->sprites[12] = sprite_copy_draw_context_head(resource);
        resource = sprite_file_find_group(battle_menu_sprites, 0x66);
        state->sprites[13] = sprite_copy_draw_context_head(resource);

        state->state = 1;
        state->depth_20 = -1.3f;
        break;
    case 1:
        if (battle_menu_icon_blink > 1.0 || 0.0 > battle_menu_icon_blink) {
            battle_menu_icon_blink_direction *= -1;
        }

        y = -1.1003001f;
        battle_menu_icon_blink += ((f32)battle_menu_icon_blink_direction) / 15.0f;
        sprite_group_emit_battle_menu(state->sprites[0], 0, 0, y, 0.0f, 1.0f, 1.0f);
        y += 0.0001f;

        for (i = 0; i < 6; i++) {
            bits = state->menu_24[0]->enabled_02;
            if (bits & (1 << i)) {
                sprite_group_emit_battle_menu(state->sprites[i + 1], 0, 0, y, 0.0f, 1.0f, 1.0f);

                selected = state->menu_24[0]->selected_01;
                if (i == selected) {
                    scale = 1.0f;
                } else {
                    scale = 0.5f;
                }
                sprite_group_emit_battle_menu(state->sprites[i + 7], 0, 0, y, 0.0f, scale, 1.0f);
            }
        }

        y += 0.0001f;
        state->sprites[13]->x_14 = (f32)(state->menu_24[0]->selected_01 * 0x18) + sprite_file_find_group(battle_menu_sprites, 0x66)->x_14;
        sprite_group_emit_battle_menu(state->sprites[13], 0, 1, y, 0.0f, 1.0f, battle_menu_icon_blink);
        break;
    case 2:
        for (i = 0; i < 14; i++) {
            sprite_arena_release(state->sprites[i]);
            state->sprites[i] = 0;
        }
        state->state = 0xFF;
        break;
    case 0xFF:
        state->flags_18 |= 0x40;
        break;
    }
}

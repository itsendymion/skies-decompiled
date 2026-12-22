typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleMenuDrawWindowAnim {
    u8 pad_00[0x14];
    u32 color_14;
} BattleMenuDrawWindowAnim;

typedef struct BattleMenuDrawWindowIcon {
    u8 pad_00[4];
    BattleMenuDrawWindowAnim *anim_04;
    u8 pad_08[0xC];
    f32 x_14;
    f32 y_18;
} BattleMenuDrawWindowIcon;

typedef struct BattleMenuDrawWindowRow {
    s8 state_00;
    s8 value_01;
    u8 pad_02[2];
    s16 id_04;
    u8 pad_06[2];
    char *text_08;
    char *help_0C;
} BattleMenuDrawWindowRow;

typedef struct BattleMenuDrawWindowPage {
    s8 count_00;
    s8 kind_01;
    s8 enabled_02;
    s8 cursor_03;
    u8 pad_04;
    s8 page_count_05;
    u8 pad_06[2];
    BattleMenuDrawWindowRow rows_08[1];
} BattleMenuDrawWindowPage;

typedef struct BattleMenuDrawWindowWork {
    BattleMenuDrawWindowPage *page_00;
} BattleMenuDrawWindowWork;

typedef struct BattleMenuDrawWindowTask {
    u8 pad_00[0x24];
    BattleMenuDrawWindowWork *work_24;
    BattleMenuDrawWindowIcon **icons_28;
} BattleMenuDrawWindowTask;

extern s8 battle_menu_resource_count;
extern s32 battle_menu_window_frames;
extern s32 battle_menu_tab_column;
extern s32 battle_menu_row_count;
extern s32 battle_menu_loop_index;
extern char *battle_menu_text;
extern s32 battle_menu_help_shown;
extern f32 battle_menu_highlight_blink;
extern s16 battle_menu_help_y;
extern s16 battle_menu_help_x;
extern s16 battle_menu_tab_highlight_y;
extern s16 battle_menu_tab_highlight_x;
extern s16 battle_menu_tab_frame_y;
extern s16 battle_menu_tab_frame_x;
extern s16 battle_menu_cursor_y;
extern s16 battle_menu_cursor_x;
extern s32 battle_selected_slot;
extern void *battle_menu_sprites;
extern u8 game_progress[];


extern void *sprite_file_find_group(void *table, u32 index);
extern void *sprite_copy_draw_context_head(void *resource);
extern void sprite_arena_release(void *resource);
extern void sprite_group_emit_battle_menu(void *icon, u32 arg1, u32 arg2, f32 value0, f32 value1, f32 value2, f32 value3);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_queue_at_position(s32 x, s32 y, const char *text);
extern void battle_menu_draw_rows(BattleMenuDrawWindowTask *task);

void battle_menu_draw_window(BattleMenuDrawWindowTask *task)
{
    BattleMenuDrawWindowIcon *frame;
    BattleMenuDrawWindowIcon *badge;
    BattleMenuDrawWindowIcon *icon;
    f32 scale;

    switch (task->work_24->page_00->kind_01) {
    case 0:
    case 1:
    case 2:
        battle_menu_row_count = task->work_24->page_00->count_00;
        if (battle_menu_row_count > 0) {
            sprite_arena_release(task->icons_28[1]);
            task->icons_28[1] = 0;
            switch (battle_menu_row_count) {
            case 1:
                task->icons_28[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x2D));
                break;
            case 2:
                task->icons_28[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x2E));
                break;
            case 3:
                task->icons_28[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x2F));
                break;
            case 4:
                task->icons_28[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x30));
                break;
            case 5:
                task->icons_28[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x31));
                break;
            default:
                task->icons_28[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x31));
                break;
            }
            sprite_group_emit_battle_menu(task->icons_28[1], 0, 0, 0.001f * (f32)battle_menu_loop_index + -1.199f,
                        0.0f, 1.0f, 1.0f);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    default:
        frame = sprite_file_find_group(battle_menu_sprites, 0x22);
        icon = sprite_file_find_group(battle_menu_sprites, 0x21);
        switch (task->work_24->page_00->kind_01) {
        case 4:
            icon->anim_04->color_14 = 0xC8400000;
            break;
        case 6:
            icon->anim_04->color_14 = 0xC8000040;
            break;
        case 7:
            icon->anim_04->color_14 = 0xC82A2000;
            break;
        case 3:
            icon->anim_04->color_14 = 0xC8004000;
            break;
        case 5:
            icon->anim_04->color_14 = 0xC820002A;
            break;
        case 8:
            icon->anim_04->color_14 = 0xDC101820;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        default:
            icon->anim_04->color_14 = 0xC8101010;
            break;
        }
        sprite_group_emit_battle_menu(icon, 0, 0, -1.191f, 0.0f, 1.0f, 1.0f);
        sprite_group_emit_battle_menu(frame, 0, 0, -1.191f, 0.0f, 1.0f, 1.0f);
        break;
    }

    scale = text_style_get_depth();
    text_style_set_depth(-1.0899f);
    battle_menu_draw_rows(task);
    text_style_set_depth(scale);

    switch (task->work_24->page_00->kind_01) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        for (battle_menu_loop_index = 0; battle_menu_loop_index < battle_menu_resource_count; battle_menu_loop_index++) {
            switch (task->work_24->page_00->kind_01) {
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                battle_menu_tab_column = task->work_24->page_00->kind_01 - 3;
                if (battle_menu_loop_index != 0 &&
                    (task->work_24->page_00->enabled_02 & (1 << (battle_menu_loop_index - 1)))) {
                    battle_menu_window_frames++;
                    if (battle_menu_loop_index == task->work_24->page_00->kind_01 - 2) {
                        sprite_group_emit_battle_menu(task->icons_28[battle_menu_loop_index], 0, 0, -1.188f,
                                    0.0f, 1.0f, 1.0f);
                    } else {
                        sprite_group_emit_battle_menu(task->icons_28[battle_menu_loop_index], 0, 0,
                                    0.001f * (f32)battle_menu_loop_index + -1.199f,
                                    0.0f, 0.5f, 1.0f);
                    }
                }
                break;
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
                switch ((s8)game_progress[battle_selected_slot + 0x328]) {
                case 0:
                    badge = sprite_file_find_group(battle_menu_sprites, 0x45);
                    break;
                case 1:
                    badge = sprite_file_find_group(battle_menu_sprites, 0x46);
                    break;
                case 2:
                    badge = sprite_file_find_group(battle_menu_sprites, 0x47);
                    break;
                case 3:
                    badge = sprite_file_find_group(battle_menu_sprites, 0x48);
                    break;
                case 4:
                    badge = sprite_file_find_group(battle_menu_sprites, 0x49);
                    break;
                case 5:
                    badge = sprite_file_find_group(battle_menu_sprites, 0x4A);
                    break;
                case -1:
                case 6:
                    badge = sprite_file_find_group(battle_menu_sprites, 0x45);
                    break;
                }
                sprite_arena_release(task->icons_28[2]);
                task->icons_28[2] = sprite_copy_draw_context_head(badge);
                battle_menu_tab_column = task->work_24->page_00->kind_01 - 9;
                if (battle_menu_loop_index != 0 &&
                    (task->work_24->page_00->enabled_02 & (1 << (battle_menu_loop_index - 1)))) {
                    if (battle_menu_loop_index == task->work_24->page_00->kind_01 - 8) {
                        sprite_group_emit_battle_menu(task->icons_28[battle_menu_loop_index], 0, 0, -1.188f,
                                    0.0f, 1.0f, 1.0f);
                    } else {
                        sprite_group_emit_battle_menu(task->icons_28[battle_menu_loop_index], 0, 0,
                                    0.001f * (f32)battle_menu_loop_index + -1.199f,
                                    0.0f, 0.5f, 1.0f);
                    }
                }
                break;
            }
        }
        switch (task->work_24->page_00->kind_01) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (battle_menu_window_frames > 1) {
                icon = sprite_file_find_group(battle_menu_sprites, 0x5C);
                icon->x_14 = (f32)(battle_menu_tab_frame_x + battle_menu_tab_column * 0x30);
                icon->y_18 = (f32)battle_menu_tab_frame_y;
                sprite_group_emit_battle_menu(icon, 0, 0, -1.09f, 0.0f, 1.0f, 1.0f);
                icon = sprite_file_find_group(battle_menu_sprites, 0x5D);
                icon->x_14 = (f32)(battle_menu_tab_highlight_x + battle_menu_tab_column * 0x30);
                icon->y_18 = (f32)battle_menu_tab_highlight_y;
                sprite_group_emit_battle_menu(icon, 0, 1, -1.07f, 0.0f, 1.0f, battle_menu_highlight_blink);
            }
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            if (task->work_24->page_00->cursor_03 == -1) {
                icon = sprite_file_find_group(battle_menu_sprites, 0x5C);
                icon->x_14 = (f32)(battle_menu_tab_frame_x + battle_menu_tab_column * 0x30);
                icon->y_18 = (f32)battle_menu_tab_frame_y;
                sprite_group_emit_battle_menu(icon, 0, 0, -1.09f, 0.0f, 1.0f, 1.0f);
                icon = sprite_file_find_group(battle_menu_sprites, 0x5D);
                icon->x_14 = (f32)(battle_menu_tab_highlight_x + battle_menu_tab_column * 0x30);
                icon->y_18 = (f32)battle_menu_tab_highlight_y;
                sprite_group_emit_battle_menu(icon, 0, 1, -1.07f, 0.0f, 1.0f, battle_menu_highlight_blink);
            }
            break;
        }
        break;
    case 0:
    case 1:
    case 2:
        break;
    }

    if (task->work_24->page_00->cursor_03 != -1) {
        icon = sprite_file_find_group(battle_menu_sprites, 0x5E);
        icon->x_14 = (f32)battle_menu_cursor_x;
        icon->y_18 = (f32)(battle_menu_cursor_y + task->work_24->page_00->cursor_03 * 0x18);
        sprite_group_emit_battle_menu(icon, 0, 1, -1.09f, 0.0f, 1.0f, 1.0f);
        if (task->work_24->page_00->page_count_05 > 1) {
            icon = sprite_file_find_group(battle_menu_sprites, 0x3A);
            sprite_group_emit_battle_menu(icon, 0, 0, -1.09f, 0.0f, 1.0f, 1.0f);
            icon = sprite_file_find_group(battle_menu_sprites, 0x3C);
            sprite_group_emit_battle_menu(icon, 0, 1, -1.08f, 0.0f, 1.0f, 1.0f);
            icon = sprite_file_find_group(battle_menu_sprites, 0x3D);
            sprite_group_emit_battle_menu(icon, 0, 1, -1.07f, 0.0f, 1.0f, battle_menu_highlight_blink);
        }
    }

    if (battle_menu_help_shown == 1) {
        BattleMenuDrawWindowIcon *cursor;
        f32 text_scale;

        cursor = task->icons_28[0];
        if (task->work_24->page_00->cursor_03 > 2) {
            cursor->y_18 = -108.0f + ((BattleMenuDrawWindowIcon *)sprite_file_find_group(battle_menu_sprites, 0x3B))->y_18;
        } else {
            cursor->y_18 = ((BattleMenuDrawWindowIcon *)sprite_file_find_group(battle_menu_sprites, 0x3B))->y_18;
        }
        sprite_group_emit_battle_menu(cursor, 0, 0, -1.0500001f, 0.0f, 1.0f, 1.0f);
        text_scale = text_style_get_depth();
        text_style_set_depth(-1.0499f);
        battle_menu_text = task->work_24->page_00->rows_08[task->work_24->page_00->cursor_03].help_0C;
        if (task->work_24->page_00->cursor_03 > 2) {
            text_queue_at_position(battle_menu_help_x, -108.0f + (f32)battle_menu_help_y, battle_menu_text);
        } else {
            text_queue_at_position(battle_menu_help_x, battle_menu_help_y, battle_menu_text);
        }
        text_style_set_depth(text_scale);
    }
}

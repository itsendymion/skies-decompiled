typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;

typedef struct BattleMenuDisplayTaskConfig {
    s8 value_00;
    s8 type_01;
    u8 value_02;
    s8 index_03;
    u8 value_04[2];
    s8 mode_06;
    u8 flags_07;
} BattleMenuDisplayTaskConfig;

typedef struct BattleMenuDisplayTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[6];
    float value_20;
    BattleMenuDisplayTaskConfig **config_24;
    void **resources_28;
} BattleMenuDisplayTaskTask;

extern s8 battle_menu_resource_count;
extern s32 battle_menu_window_frames;
extern s32 battle_menu_loop_index;
extern s32 lbl_80346AEC;
extern s32 battle_menu_help_shown;
extern float battle_menu_highlight_blink;
extern s8 battle_menu_highlight_blink_direction;
extern s8 battle_menu_scroll_direction;
extern u16 battle_menu_help_y;
extern u16 battle_menu_help_x;
extern u16 battle_menu_tab_highlight_y;
extern u16 battle_menu_tab_highlight_x;
extern u16 battle_menu_tab_frame_y;
extern u16 battle_menu_tab_frame_x;
extern u16 battle_menu_count_y;
extern u16 battle_menu_count_x;
extern u16 battle_menu_row_text_y;
extern u16 battle_menu_row_text_x;
extern u16 battle_menu_cursor_y;
extern u16 battle_menu_cursor_x;
extern s32 battle_party_left_to_act;
extern void *battle_menu_sprites;

extern void *sprite_file_find_group(void *resource, s32 index);
extern void *sprite_copy_draw_context_head(void *resource);
extern void *arena_allocate_tracked(s32 size);
extern void sprite_arena_release(void *resource);
extern void battle_menu_draw_window(BattleMenuDisplayTaskTask *task);

void battle_menu_display_task(BattleMenuDisplayTaskTask *task) {
    BattleMenuDisplayTaskConfig *config;
    s32 type;
    s32 state = task->state_19;

    switch (state) {
    case 0:
        goto initialize;
    case 0xFE:
        goto initialize;
    case 1:
        goto tick;
    case 2:
        goto cleanup;
    case 0xFF:
        goto terminal;
    default:
        goto done;
    }

initialize:
        battle_menu_help_shown = 0;
        lbl_80346AEC = 0;
        config = *task->config_24;
        type = config->type_01;
        if (type == 2)
            goto type2;
        if (type < 2) {
            if (type == 0)
                goto type0;
            if (type >= 0)
                goto type1;
            goto common_type;
        }
        if (type >= 0xF)
            goto common_type;
        if (type >= 9)
            goto type5;
        goto type7;

type0:
            battle_menu_resource_count = 2;
            task->resources_28 = arena_allocate_tracked(8);
            task->resources_28[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x2F));
            battle_menu_cursor_x = 0x115;
            battle_menu_cursor_y = 0x12A;
            battle_menu_row_text_x = 0x144;
            battle_menu_row_text_y = 0x12D;
            battle_menu_count_x = 0x21C;
            battle_menu_count_y = 0x12D;
            goto common_type;
type1:
            battle_menu_resource_count = 2;
            task->resources_28 = arena_allocate_tracked(8);
            task->resources_28[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x2F));
            battle_menu_cursor_x = 0x115;
            battle_menu_cursor_y = 0x12A;
            battle_menu_row_text_x = 0x144;
            battle_menu_row_text_y = 0x12D;
            battle_menu_count_x = 0x21C;
            battle_menu_count_y = 0x12D;
            goto common_type;
type2:
            battle_menu_resource_count = 2;
            task->resources_28 = arena_allocate_tracked(8);
            task->resources_28[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x2E));
            battle_menu_cursor_x = 0x115;
            battle_menu_cursor_y = 0x12A;
            battle_menu_row_text_x = 0x144;
            battle_menu_row_text_y = 0x12D;
            battle_menu_count_x = 0x21C;
            battle_menu_count_y = 0x12D;
            goto common_type;
type7:
                battle_menu_resource_count = 7;
                task->resources_28 = arena_allocate_tracked(0x1C);
                task->resources_28[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x3E));
                task->resources_28[2] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x3F));
                task->resources_28[3] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x40));
                task->resources_28[4] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x41));
                task->resources_28[5] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x42));
                task->resources_28[6] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x43));
                battle_menu_cursor_x = 0x115;
                battle_menu_cursor_y = 0x12A;
                battle_menu_row_text_x = 0x144;
                battle_menu_row_text_y = 0x12D;
                battle_menu_count_x = 0x21C;
                battle_menu_count_y = 0x12D;
                battle_menu_tab_frame_x = 0x113;
                battle_menu_tab_frame_y = 0x111;
                battle_menu_tab_highlight_x = 0x10E;
                battle_menu_tab_highlight_y = 0x10B;
            goto common_type;
type5:
                battle_menu_resource_count = 5;
                task->resources_28 = arena_allocate_tracked(0x14);
                task->resources_28[1] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x44));
                task->resources_28[2] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x45));
                task->resources_28[3] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x4B));
                task->resources_28[4] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x4C));
                battle_menu_cursor_x = 0x115;
                battle_menu_cursor_y = 0x12A;
                battle_menu_row_text_x = 0x144;
                battle_menu_row_text_y = 0x12D;
                battle_menu_count_x = 0x21C;
                battle_menu_count_y = 0x12D;
                battle_menu_tab_frame_x = 0x113;
                battle_menu_tab_frame_y = 0x111;
                battle_menu_tab_highlight_x = 0x10E;
                battle_menu_tab_highlight_y = 0x10B;
common_type:
        battle_menu_highlight_blink_direction = 1;
        battle_menu_highlight_blink = 0.0f;
        task->resources_28[0] = sprite_copy_draw_context_head(sprite_file_find_group(battle_menu_sprites, 0x3B));
        battle_menu_help_x = 0x20;
        battle_menu_help_y = 0x18D;
        battle_menu_scroll_direction = 0;
        task->state_19 = 1;
        task->value_20 = -1.3f;
        goto done;
tick:
        if (battle_party_left_to_act == 0) {
            battle_menu_window_frames = 0;
            config = *task->config_24;
            battle_menu_help_shown = (config->flags_07 >> 1) & 1;
            if (battle_menu_highlight_blink > 1.0 || 0.0 > battle_menu_highlight_blink)
                battle_menu_highlight_blink_direction *= -1;
            battle_menu_highlight_blink += (float)(s8)battle_menu_highlight_blink_direction / 15.0f;
            if ((*task->config_24)->flags_07 & 1) {
                switch ((*task->config_24)->mode_06) {
                case 0:
                    battle_menu_scroll_direction = 0;
                    break;
                case 1:
                    battle_menu_scroll_direction = -1;
                    (*task->config_24)->index_03--;
                    if ((*task->config_24)->index_03 < 0)
                        (*task->config_24)->index_03 = (*task->config_24)->value_00 - 1;
                    break;
                case 2:
                    battle_menu_scroll_direction = 1;
                    (*task->config_24)->index_03++;
                    if ((*task->config_24)->index_03 >= (*task->config_24)->value_00)
                        (*task->config_24)->index_03 = 0;
                    break;
                }
                battle_menu_draw_window(task);
            }
        }
        goto done;
cleanup:
        battle_menu_loop_index = 0;
        while (battle_menu_loop_index < battle_menu_resource_count) {
            sprite_arena_release(task->resources_28[battle_menu_loop_index]);
            task->resources_28[battle_menu_loop_index] = 0;
            battle_menu_loop_index++;
        }
        battle_menu_resource_count = 0;
        task->state_19 = -1;
        goto done;
terminal:
        task->flags_18 |= 0x40;
done:
        return;
}

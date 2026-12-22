typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleMenuDrawRowsRow {
    s8 state_00;
    s8 value_01;
    u8 pad_02[2];
    s16 id_04;
    u8 pad_06[2];
    char *text_08;
    u8 pad_0C[4];
} BattleMenuDrawRowsRow;

typedef struct BattleMenuDrawRowsPage {
    s8 count_00;
    s8 kind_01;
    u8 pad_02[6];
    BattleMenuDrawRowsRow rows_08[1];
} BattleMenuDrawRowsPage;

typedef struct BattleMenuDrawRowsWork {
    BattleMenuDrawRowsPage *page_00;
} BattleMenuDrawRowsWork;

typedef struct BattleMenuDrawRowsTask {
    u8 pad_00[0x24];
    BattleMenuDrawRowsWork *work_24;
} BattleMenuDrawRowsTask;

typedef struct BattleMenuDrawRowsAnim {
    u8 pad_00[0x14];
    s32 frame_14;
} BattleMenuDrawRowsAnim;

typedef struct BattleMenuDrawRowsIcon {
    u8 pad_00[4];
    BattleMenuDrawRowsAnim *anim_04;
    u8 pad_08[0xC];
    f32 x_14;
    f32 y_18;
} BattleMenuDrawRowsIcon;

extern s16 battle_menu_count_y;
extern s16 battle_menu_count_x;
extern s16 battle_menu_row_text_y;
extern s16 battle_menu_row_text_x;
extern char *battle_menu_text;
extern f32 battle_menu_icon_brightness;
extern s32 battle_selected_slot;
extern void *battle_menu_sprites;
extern u8 game_progress[];
extern u8 *battle_members[];

extern void *text_queue_at_position(s16 x, s16 y, const char *text);
extern void *text_add_debug_line(s16 x, s16 y, const char *format, ...);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(u32 color);
extern void text_colour_stack_pop(s32 mode);
extern void *sprite_file_find_group(void *table, u32 index);
extern void sprite_group_emit_battle_menu(void *icon, u32 arg1, u32 arg2, f32 value0, f32 value1, f32 value2, f32 value3);
extern void battle_element_icon_colour(void *icon);

void battle_menu_draw_rows(BattleMenuDrawRowsTask *task)
{
    BattleMenuDrawRowsIcon *icon;
    s32 i;

    for (i = 0; i < task->work_24->page_00->count_00; i++) {
        battle_menu_text = task->work_24->page_00->rows_08[i].text_08;
        switch (task->work_24->page_00->rows_08[i].state_00) {
        case 1:
            text_queue_at_position(battle_menu_row_text_x, (s16)(battle_menu_row_text_y + i * 0x18), battle_menu_text);
            if (task->work_24->page_00->rows_08[i].value_01 == -1) {
                text_queue_at_position(battle_menu_count_x, (s16)(battle_menu_count_y + i * 0x18), "E");
            } else if (task->work_24->page_00->rows_08[i].value_01 != -2) {
                text_add_debug_line(battle_menu_count_x, (s16)(battle_menu_count_y + i * 0x18), "%2d",
                            task->work_24->page_00->rows_08[i].value_01);
            }
            battle_menu_icon_brightness = 1.0f;
            break;
        case 0:
            text_colour_stack_push();
            text_style_set_colour(0xFF606060);
            text_queue_at_position(battle_menu_row_text_x, (s16)(battle_menu_row_text_y + i * 0x18), battle_menu_text);
            if (task->work_24->page_00->rows_08[i].value_01 == -1) {
                text_queue_at_position(battle_menu_count_x, (s16)(battle_menu_count_y + i * 0x18), "\x82\x64");
            } else if (task->work_24->page_00->rows_08[i].value_01 != -2) {
                text_add_debug_line(battle_menu_count_x, (s16)(battle_menu_count_y + i * 0x18), "%2d",
                            task->work_24->page_00->rows_08[i].value_01);
            }
            text_colour_stack_pop(1);
            battle_menu_icon_brightness = 0.5f;
            break;
        }

        switch (task->work_24->page_00->kind_01) {
        case 4:
            icon = sprite_file_find_group(battle_menu_sprites, 0x4E);
            break;
        case 6:
            icon = sprite_file_find_group(battle_menu_sprites, 0x50);
            break;
        case 7:
            icon = sprite_file_find_group(battle_menu_sprites, 0x51);
            break;
        case 3:
            icon = sprite_file_find_group(battle_menu_sprites, 0x4D);
            break;
        case 5:
            icon = sprite_file_find_group(battle_menu_sprites, 0x4F);
            break;
        case 8:
            icon = sprite_file_find_group(battle_menu_sprites, 0x52);
            break;
        case 0:
        case 10:
            switch ((s8)game_progress[battle_selected_slot + 0x328]) {
            case 0:
                icon = sprite_file_find_group(battle_menu_sprites, 0x53);
                break;
            case 1:
                icon = sprite_file_find_group(battle_menu_sprites, 0x54);
                break;
            case 2:
                icon = sprite_file_find_group(battle_menu_sprites, 0x55);
                break;
            case 3:
                icon = sprite_file_find_group(battle_menu_sprites, 0x56);
                break;
            case 4:
                icon = sprite_file_find_group(battle_menu_sprites, 0x57);
                break;
            case 5:
                icon = sprite_file_find_group(battle_menu_sprites, 0x58);
                break;
            case -1:
            case 6:
                icon = sprite_file_find_group(battle_menu_sprites, 0x53);
                break;
            }
            if (task->work_24->page_00->rows_08[i].id_04 == *(s16 *)(battle_members[battle_selected_slot] + 0xB6) &&
                task->work_24->page_00->kind_01 == 10) {
                battle_element_icon_colour(icon);
            } else {
                icon->anim_04->frame_14 = -1;
            }
            break;
        case 11:
            icon = sprite_file_find_group(battle_menu_sprites, 0x5A);
            break;
        case 12:
            icon = sprite_file_find_group(battle_menu_sprites, 0x5B);
            break;
        case 9:
            icon = sprite_file_find_group(battle_menu_sprites, 0x59);
            break;
        case 13:
        case 14:
        default:
            icon = sprite_file_find_group(battle_menu_sprites, 0x59);
            break;
        }
        icon->x_14 = 284.0f;
        icon->y_18 = (f32)(i * 0x18 + 0x12D);
        sprite_group_emit_battle_menu(icon, 0, 0, -1.188f, 0.0f, battle_menu_icon_brightness, 1.0f);
    }
}

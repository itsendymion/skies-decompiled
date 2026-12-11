typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipItemMenuCursorStepInput {
    u32 currentButtons;
    u32 previousButtons;
    u32 pressedButtons;
    u32 directionFlags;
    u32 releasedButtons;
    u32 analogX;
    u32 analogY;
    u32 triggerLeft;
    u32 triggerRight;
} ShipItemMenuCursorStepInput;

typedef struct ShipItemMenuCursorStepMenu {
    u8 pad_00[5];
    s8 mode_05;
    s8 page_06;
    s8 cursor_07;
    u8 pad_08[2];
    s8 flag_0A;
    u8 pad_0B[5];
    s8 slots_10[6];
} ShipItemMenuCursorStepMenu;

extern ShipItemMenuCursorStepInput lbl_8030A6D4[];
extern s32 active_pad_index;

extern void ship_battle_list_set_highlighted_row(s8 cursor);
extern void ship_name_caption_set_hidden(s32 mode);
extern void ship_battle_list_set_header_cursor(s8 value);
extern void ship_battle_list_set_flag_31(s8 value);
extern void ship_battle_list_set_selected_tab(s8 value);
extern void *sound_effect_play(s32 first, s32 second, s32 third);
extern s32 ship_item_page_step(s32 mode, s32 page);
extern s32 ship_item_list_mode_step(s32 mode);
extern void ship_item_page_collect(s8 *slots, s32 mode, s32 page);
extern void ship_item_menu_build_rows(s32 mode, s32 page, s8 *slots);

static inline s32 menu_find_slot(ShipItemMenuCursorStepMenu *menu, s32 cursor, s32 direction)
{
    s32 step;
    s32 i;

    if (cursor < -1) {
        cursor = 5;
    }
    if (cursor > 5) {
        cursor = -1;
    }
    step = direction > -1 ? direction : -1;
    step = step < 1 ? step : 1;
    if (step != 0) {
        for (i = 0; i < 7; i++) {
            if (cursor < 0 || menu->slots_10[cursor] >= 0) {
                break;
            }
            cursor += step;
            if (cursor < -1) {
                cursor = 5;
            }
            if (cursor > 5) {
                cursor = -1;
            }
        }
    }
    return cursor;
}

void ship_item_menu_cursor_step(ShipItemMenuCursorStepMenu *menu)
{
    s32 cursor;
    s32 base;
    s32 direction;
    u32 flags;
    s32 page;
    s32 mode;

    if (menu == 0) {
        return;
    }
    flags = lbl_8030A6D4[active_pad_index].directionFlags;
    base = menu->cursor_07;
    direction = 0;
    if ((flags & 8) != 0) {
        direction = -1;
    }
    if ((flags & 4) != 0) {
        direction++;
    }
    cursor = menu_find_slot(menu, base + direction, direction);
    ship_battle_list_set_highlighted_row(cursor);
    if (menu->cursor_07 != cursor) {
        if (menu != 0) {
            menu->flag_0A = 0;
        }
        ship_name_caption_set_hidden(1);
        ship_battle_list_set_header_cursor(cursor < 0);
        ship_battle_list_set_flag_31(cursor >= 0);
        sound_effect_play(0xF, 1, 0);
    } else if (cursor >= 0) {
        page = ship_item_page_step(menu->mode_05, menu->page_06);
        if (menu->page_06 != page) {
            menu->page_06 = page;
            ship_item_page_collect(menu->slots_10, menu->mode_05, menu->page_06);
            cursor = menu_find_slot(menu, menu->cursor_07, -1);
            ship_battle_list_set_highlighted_row(cursor);
            ship_item_menu_build_rows(menu->mode_05, menu->page_06, menu->slots_10);
            if (menu != 0) {
                menu->flag_0A = 0;
            }
            ship_name_caption_set_hidden(1);
            sound_effect_play(0xF, 1, 0);
        }
    } else {
        mode = ship_item_list_mode_step(menu->mode_05);
        if (menu->mode_05 != mode) {
            menu->mode_05 = mode;
            menu->page_06 = 0;
            ship_battle_list_set_selected_tab(menu->mode_05 + 6);
            ship_item_page_collect(menu->slots_10, menu->mode_05, menu->page_06);
            ship_item_menu_build_rows(menu->mode_05, menu->page_06, menu->slots_10);
            sound_effect_play(0xF, 1, 0);
        }
    }
    menu->cursor_07 = cursor;
}

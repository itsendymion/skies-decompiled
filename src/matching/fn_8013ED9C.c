typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Item {
    s16 id;
    s8 count;
    u8 other;
} Item;

typedef struct ShipChoiceGridSetSlotAndRowCommand {
    s8 row;
    s8 column;
    s8 slot;
    s8 value;
    s8 row_value;
} ShipChoiceGridSetSlotAndRowCommand;

typedef struct BattleMenuHeader {
    s8 state_00;
    s8 command_state_01;
} BattleMenuHeader;

typedef struct ShipCommandMenuItemMenu {
    BattleMenuHeader header;
    s8 column_02;
    u8 pad_03[2];
    s8 mode_05;
    s8 page_06;
    s8 cursor_07;
    s8 selected_08;
    u8 pad_09;
    s8 flag_0A;
    u8 pad_0B[5];
    s8 slots_10[6];
} ShipCommandMenuItemMenu;

typedef struct ShipCommandMenuItemController {
    u8 pad_00[8];
    u32 flags_08;
} ShipCommandMenuItemController;

extern ShipCommandMenuItemController *pad_record_table[];
extern char *item_descriptions[];
extern char *ship_item_descriptions[];
extern char ship_blank_name_text[1];

extern s8 *ship_party_record(void);
extern s32 ship_command_row_available(s32 slot, s32 column, s32 kind, s32 value, s32 count);
extern s32 ship_party_row_cursor_step(s32 slot, s32 column, s32 kind, s32 value, s32 limit);
extern void ship_choice_grid_set_slot_and_row(ShipChoiceGridSetSlotAndRowCommand *command);
extern void ship_command_column_replay(s32 index, s32 count);
extern void ship_name_caption_set_hidden(s32 mode);
extern void ship_rank_panel_set_selection(s8 selection);
extern void ship_grid_panel_set_byte_02(s32 mode);
extern void *sound_effect_play(s32 first, s32 second, s32 third);
extern s32 ship_item_usable_index(s32 mode, Item *items, s32 index);
extern s8 ship_item_list_mode_first_usable(void);
extern void ship_item_menu_cursor_step(ShipCommandMenuItemMenu *menu);
extern s32 ship_item_page_collect(s8 *slots, s32 mode, s32 page);
extern void ship_item_menu_publish(s32 mode, s32 page, s32 cursor, s8 *slots);
extern void ship_item_record_placement(s32 column, s32 selected, s32 mode, s8 *slots, s32 cursor);
extern void ship_battle_list_set_hidden(s32 mode);
extern void ship_name_caption_set_side(s8 page);
extern void ship_name_caption_set_text(char *text);

static inline s32 party_count(void) {
    s32 count = 0;
    s8 *party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++)
            if (party[count] < 0)
                break;
    }
    return count;
}

static inline s32 party_size(void) {
    return party_count();
}

static inline Item *get_items(s32 mode) {
    Item *items = 0;
    s8 *base;
    switch (mode) {
    case 0:
        base = ship_party_record();
        if (base != 0) items = (Item *)(base + 0x14E);
        break;
    case 1:
        base = ship_party_record();
        if (base != 0) items = (Item *)(base + 0xE);
        break;
    }
    return items;
}

static inline s32 slot_item(s32 mode, s8 *slots, s32 index) {
    s32 id = -1;
    Item *items = get_items(mode);
    if (items != 0 && slots != 0 && index >= 0 && index < 6)
        id = ship_item_usable_index(mode, items, slots[index]);
    return id;
}

static inline void set_active(ShipCommandMenuItemMenu *menu, s32 active) {
    if (menu != 0)
        menu->flag_0A = active;
    ship_name_caption_set_hidden(!active);
}

static inline s32 get_kind(s32 mode) {
    s32 kind = -1;
    switch (mode) {
    case 0: kind = 1; break;
    case 1: kind = 2; break;
    }
    return kind;
}

static inline s32 get_limit(s32 mode) {
    s32 limit = -1;
    switch (mode) {
    case 0: limit = 9; break;
    case 1: limit = 10; break;
    }
    return limit;
}

static inline s32 first_free(s32 column, s32 kind, s32 count) {
    s32 slot;
    for (slot = 0; slot >= 0 && slot < count && ship_command_row_available(slot, column, kind, 0, count) == 0; slot++) {
    }
    return slot;
}

static inline s32 first_free_slot(ShipCommandMenuItemMenu *menu, s32 kind) {
    s32 count;
    s32 slot;
    s32 column;
    s32 value;

    column = menu->column_02;
    count = party_size();
    slot = first_free(column, kind, count);
    value = slot > -1 ? slot : -1;
    value = value < count ? value : count;
    if (value < 0 || value >= count) {
        value = -1;
    }
    return value;
}

static inline s32 item_ok(s32 mode, s8 *slots, s32 index) {
    s32 found = 0;
    if (slot_item(mode, slots, index) >= 0)
        found = 1;
    return found;
}

static inline s32 has_item(s32 mode, s8 *slots, s32 cursor) {
    s32 found = 0;
    if (cursor >= 0) {
        if (item_ok(mode, slots, cursor))
            found = 1;
    }
    return found;
}

static inline void show_description(s32 mode, s8 *slots, s32 cursor) {
    char *text = 0;
    s32 page = 3 <= cursor;
    s32 id = slot_item(mode, slots, cursor);
    if (id >= 0) {
        switch (mode) {
        case 0: text = ship_item_descriptions[(u32)(id - 0x1E0)]; break;
        case 1: text = item_descriptions[(u32)(id - 0xF0)]; break;
        }
    }
    ship_name_caption_set_side(page);
    if (text == 0)
        text = ship_blank_name_text;
    ship_name_caption_set_text(text);
}

static inline void describe(ShipCommandMenuItemMenu *menu) {
    if (menu != 0)
        show_description(menu->mode_05, menu->slots_10, menu->cursor_07);
}

static inline s32 close_description(ShipCommandMenuItemMenu *menu) {
    s32 closed = 0;
    if (pad_record_table[0]->flags_08 & 0xF0F) {
        set_active(menu, 0);
        sound_effect_play(0xF, 1, 7);
        closed = 1;
    }
    return closed;
}

static inline void clear_cells(s32 column, s32 selected) {
    ShipChoiceGridSetSlotAndRowCommand clear_last;
    ShipChoiceGridSetSlotAndRowCommand clear_first;

    clear_first.row = selected;
    clear_first.column = column;
    clear_first.slot = 1;
    clear_first.value = clear_first.row_value = -1;
    ship_choice_grid_set_slot_and_row(&clear_first);
    clear_last.row = selected;
    clear_last.column = column;
    clear_last.slot = 3;
    clear_last.value = clear_last.row_value = -1;
    ship_choice_grid_set_slot_and_row(&clear_last);
}

static inline void clear_selection(ShipCommandMenuItemMenu *menu, s32 count) {
    if (menu != 0) {
        s32 column = menu->column_02;
        clear_cells(column, menu->selected_08);
        ship_command_column_replay(menu->column_02, count);
        set_active(menu, 0);
    }
}

s32 ship_command_menu_item(BattleMenuHeader *entry) {
    ShipCommandMenuItemMenu *menu = (ShipCommandMenuItemMenu *)entry;
    s32 result;
    result = 0;
    switch (entry->command_state_01) {
    case 0:
        menu->mode_05 = ship_item_list_mode_first_usable();
        menu->page_06 = 0;
        menu->cursor_07 = -1;
        entry->command_state_01 = 1;
    case 1:
        ship_item_page_collect(menu->slots_10, menu->mode_05, menu->page_06);
        ship_item_menu_publish(menu->mode_05, menu->page_06, menu->cursor_07, menu->slots_10);
        ship_rank_panel_set_selection(-1);
        set_active(menu, 0);
        entry->command_state_01 = 2;
    case 2:
        ship_item_menu_cursor_step(menu);
        if (pad_record_table[0]->flags_08 & 0x200) {
            ship_battle_list_set_hidden(1);
            set_active(menu, 0);
            sound_effect_play(0xF, 1, 7);
            result = 1;
        } else if (pad_record_table[0]->flags_08 & 0x100) {
            if (!item_ok(menu->mode_05, menu->slots_10, menu->cursor_07)) {
                sound_effect_play(0xF, 1, 3);
            } else {
                set_active(menu, 0);
                ship_grid_panel_set_byte_02(0);
                sound_effect_play(0xF, 1, 2);
                entry->command_state_01 = 4;
            }
        } else if (pad_record_table[0]->flags_08 & 0x400) {
            if (has_item(menu->mode_05, menu->slots_10, menu->cursor_07)) {
                describe(menu);
                set_active(menu, 1);
                sound_effect_play(0xF, 1, 6);
                entry->command_state_01 = 3;
            }
        }
        break;
    case 3:
        if (close_description(menu)) {
            entry->command_state_01 = 2;
        }
        break;
    case 4:
        menu->selected_08 = first_free_slot(menu, get_kind(menu->mode_05));
        entry->command_state_01 = 5;
    case 5:
        menu->selected_08 = ship_party_row_cursor_step(menu->selected_08, menu->column_02, get_kind(menu->mode_05), 0,
                                        get_limit(menu->mode_05));
        if (pad_record_table[0]->flags_08 & 0x200) {
            clear_selection(menu, party_size());
            ship_rank_panel_set_selection(-1);
            ship_grid_panel_set_byte_02(1);
            sound_effect_play(0xF, 1, 7);
            entry->command_state_01 = 1;
        } else if (pad_record_table[0]->flags_08 & 0x100) {
            if (!item_ok(menu->mode_05, menu->slots_10, menu->cursor_07)) {
                sound_effect_play(0xF, 1, 3);
            } else {
                ship_item_record_placement(menu->column_02, menu->selected_08, menu->mode_05, menu->slots_10,
                            menu->cursor_07);
                ship_rank_panel_set_selection(-1);
                ship_grid_panel_set_byte_02(1);
                set_active(menu, 0);
                sound_effect_play(0xF, 1, 2);
                entry->command_state_01 = 6;
            }
        }
        break;
    case 6:
        ship_battle_list_set_hidden(1);
        set_active(menu, 0);
        result = 2;
        break;
    }
    return result;
}

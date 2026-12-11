typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipChoiceGridSetSlotAndRowCommand {
    s8 row;
    s8 column;
    s8 slot;
    s8 value;
    s8 row_value;
} ShipChoiceGridSetSlotAndRowCommand;

typedef struct ShipCommandMenuPickSlotKind6Menu {
    u8 pad_00;
    s8 state_01;
    s8 column_02;
    u8 pad_03[5];
    s8 selected_08;
    u8 pad_09;
    s8 flag_0A;
} ShipCommandMenuPickSlotKind6Menu;

typedef struct ShipCommandMenuPickSlotKind6Controller {
    u8 pad_00[8];
    u32 flags_08;
} ShipCommandMenuPickSlotKind6Controller;

extern ShipCommandMenuPickSlotKind6Controller *pad_record_table[];

extern u8 *ship_party_record(void);
extern s32 ship_command_row_available(s32 slot, s32 column, s32 kind, s32 value, s32 count);
extern s32 ship_party_row_cursor_step(s32 slot, s32 column, s32 kind, s32 value, s32 limit);
extern void ship_choice_grid_set_slot_and_row(ShipChoiceGridSetSlotAndRowCommand *command);
extern void ship_command_column_replay(s32 index, s32 count);
extern void ship_name_caption_set_hidden(s32 mode);
extern void ship_rank_panel_set_selection(s8 selection);
extern void ship_grid_panel_set_byte_02(s32 mode);
extern void *sound_effect_play(s32 first, s32 second, s32 third);
extern void ship_command_record_kind6(s32 column, s32 slot);

static inline s32 first_free_slot(ShipCommandMenuPickSlotKind6Menu *menu)
{
    s32 count;
    s32 slot;
    s32 column;
    s32 value;
    u8 *party;

    column = menu->column_02;
    count = 0;
    party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if ((s8)party[count] < 0) {
                break;
            }
        }
    }
    for (slot = 0; slot >= 0 && slot < count && ship_command_row_available(slot, column, 6, 0, count) == 0; slot++) {
    }
    value = slot > -1 ? slot : -1;
    value = value < count ? value : count;
    if (value < 0 || value >= count) {
        value = -1;
    }
    return value;
}

s32 ship_command_menu_pick_slot_kind6(ShipCommandMenuPickSlotKind6Menu *menu)
{
    s32 result;
    ShipChoiceGridSetSlotAndRowCommand clear_first;
    ShipChoiceGridSetSlotAndRowCommand clear_last;

    result = 0;
    switch (menu->state_01) {
    case 0:
        menu->selected_08 = first_free_slot(menu);
        ship_grid_panel_set_byte_02(0);
        menu->state_01 = 1;
    case 1:
        menu->selected_08 = ship_party_row_cursor_step(menu->selected_08, menu->column_02, 6, 0, 0xB);
        if (pad_record_table[0]->flags_08 & 0x200) {
            s32 count;
            u8 *party;

            count = 0;
            party = ship_party_record();
            if (party != 0) {
                for (count = 0; count < 4; count++) {
                    if ((s8)party[count] < 0) {
                        break;
                    }
                }
            }
            if (menu != 0) {
                s32 selected;
                s32 column;

                column = menu->column_02;
                selected = menu->selected_08;
                clear_first.row = selected;
                clear_first.column = column;
                clear_first.slot = 1;
                clear_first.row_value = -1;
                clear_first.value = -1;
                ship_choice_grid_set_slot_and_row(&clear_first);
                clear_last.row = selected;
                clear_last.column = column;
                clear_last.slot = 3;
                clear_last.row_value = -1;
                clear_last.value = -1;
                ship_choice_grid_set_slot_and_row(&clear_last);
                ship_command_column_replay(menu->column_02, count);
                if (menu != 0) {
                    menu->flag_0A = 0;
                }
                ship_name_caption_set_hidden(1);
            }
            ship_rank_panel_set_selection(-1);
            ship_grid_panel_set_byte_02(1);
            sound_effect_play(0xF, 1, 7);
            result = 1;
        } else if (pad_record_table[0]->flags_08 & 0x100) {
            ship_command_record_kind6(menu->column_02, menu->selected_08);
            ship_rank_panel_set_selection(-1);
            ship_grid_panel_set_byte_02(1);
            sound_effect_play(0xF, 1, 2);
            menu->state_01 = 2;
        }
        break;
    case 2:
        result = 2;
        break;
    }
    return result;
}

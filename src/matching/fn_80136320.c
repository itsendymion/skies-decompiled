typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipChoiceGridSetSlotAndRowCommand {
    s8 row;
    s8 column;
    s8 slot;
    s8 value;
    s8 row_value;
} ShipChoiceGridSetSlotAndRowCommand;

typedef struct ShipTargetCursorMoveVariantController {
    u32 value_00;
    u32 value_04;
    u32 flags_08;
} ShipTargetCursorMoveVariantController;

/* Item-menu cursor state: rows cursor_08..last_09 of column_02 are marked. */
typedef struct ShipTargetCursorMoveVariantMenu {
    s8 pad_00[2];
    s8 column_02;
    s8 pad_03;
    s8 kind_04;
    s8 pad_05[3];
    s8 cursor_08;
    s8 last_09;
} ShipTargetCursorMoveVariantMenu;

extern ShipTargetCursorMoveVariantController *pad_record_table[];

extern s8 *ship_party_record(void);
extern void ship_choice_grid_set_slot_and_row(ShipChoiceGridSetSlotAndRowCommand *command);
extern void ship_command_column_replay(s32 column, s32 count);
extern s32 ship_command_row_available(s32 target, s32 row, s32 kind, s32 member, s32 count);
extern void *sound_effect_play(s32 first, s32 second, s32 third);
extern void ship_rank_panel_set_selection(s8 selection);

static inline void set_mark(ShipChoiceGridSetSlotAndRowCommand *command, s8 row, s32 column, s8 slot, s8 value, s8 row_value)
{
    command->row = row;
    command->column = (s8)column;
    command->slot = slot;
    command->row_value = row_value;
    command->value = value;
    ship_choice_grid_set_slot_and_row(command);
}

/* Clear the marks of the selected rows, step the cursor in the input direction to
   the next row ship_command_row_available accepts (twin of ship_party_row_cursor_step), and mark the new row. */
void ship_target_cursor_move_variant(ShipTargetCursorMoveVariantMenu *menu)
{
    ShipChoiceGridSetSlotAndRowCommand mark;
    ShipChoiceGridSetSlotAndRowCommand clear_first;
    ShipChoiceGridSetSlotAndRowCommand clear_last;
    s32 row;
    s32 column;
    s32 last;
    s32 count;
    s32 direction;
    s32 target;
    s32 limit;
    s32 clamped;
    s32 step;
    s32 result;
    s32 cursor;
    s32 cursor_column;
    s32 kind;
    s32 members;
    s8 *party;

    if (menu == 0) {
        return;
    }

    count = 0;
    party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) {
                break;
            }
        }
    }
    last = menu->last_09;
    column = menu->column_02;
    for (row = menu->cursor_08; row <= last; row++) {
        set_mark(&clear_first, row, column, 1, -1, -1);
        set_mark(&clear_last, row, column, 3, -1, -1);
    }
    ship_command_column_replay(menu->column_02, count);

    kind = menu->kind_04;
    cursor_column = menu->column_02;
    cursor = menu->cursor_08;
    direction = 0;
    if ((pad_record_table[0]->flags_08 & 1) != 0) {
        direction = -1;
    }
    if ((pad_record_table[0]->flags_08 & 2) != 0) {
        direction++;
    }
    members = 0;
    party = ship_party_record();
    if (party != 0) {
        for (members = 0; members < 4; members++) {
            if (party[members] < 0) {
                break;
            }
        }
    }
    if (members <= 0) {
        result = cursor;
    } else {
        target = cursor + direction;
        target = (target > 0) ? target : 0;
        limit = members - 1;
        if (target < limit) {
            limit = target;
        }
        clamped = -1;
        if (direction > -1) {
            clamped = direction;
        }
        step = (clamped < 1) ? clamped : 1;
        if (step != 0) {
            while (limit >= 0 && limit < members &&
                   ship_command_row_available(limit, cursor_column, 4, kind, members) == 0) {
                limit += step;
            }
        }
        clamped = -1;
        if (limit > -1) {
            clamped = limit;
        }
        result = members;
        if (clamped < members) {
            result = clamped;
        }
    }
    if (result < 0 || result >= members) {
        result = cursor;
    }
    if (result != cursor) {
        sound_effect_play(0xF, 1, 0);
    }
    menu->cursor_08 = (s8)result;
    menu->last_09 = menu->cursor_08;
    ship_rank_panel_set_selection(menu->cursor_08);
    set_mark(&mark, menu->cursor_08, menu->column_02, 1, 1, 0);
}

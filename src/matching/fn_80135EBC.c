typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipTargetCursorMoveState {
    u8 pad_00[2];
    s8 mode;
    u8 pad_03[1];
    s8 row;
    u8 pad_05[3];
    s8 current;
    s8 next;
} ShipTargetCursorMoveState;

typedef struct ShipTargetCursorMoveCommand {
    s8 row;
    s8 column;
    s8 slot;
    s8 value;
    s8 row_value;
} ShipTargetCursorMoveCommand;

typedef struct ShipTargetCursorMoveController {
    u8 pad_00[8];
    u32 flags_08;
} ShipTargetCursorMoveController;

extern ShipTargetCursorMoveController *pad_record_table[];
extern u8 *ship_party_record(void);
extern void ship_choice_grid_set_slot_and_row(ShipTargetCursorMoveCommand *command);
extern void ship_command_column_replay(s32 mode, s32 count);
extern int ship_command_row_available(int index, int mode, int type, int value, int limit);
extern void sound_effect_play(int first, int second, int third);
extern void ship_rank_panel_set_selection(s8 value);

static inline void mark_current(ShipTargetCursorMoveCommand *command, s8 row, int column)
{
    command->row = row;
    command->column = column;
    command->slot = 1;
    command->row_value = 0;
    command->value = 0xD;
    ship_choice_grid_set_slot_and_row(command);
}

/*
 * Clears the row markers of the current and next party rows, then steps the
 * current row from controller input (same search as ship_party_row_cursor_step's
 * find_target, with the party counts written as loops in this function) and
 * marks the new row.
 */
void ship_target_cursor_move(ShipTargetCursorMoveState *state)
{
    ShipTargetCursorMoveCommand final_command;
    ShipTargetCursorMoveCommand first_command;
    ShipTargetCursorMoveCommand second_command;
    ShipTargetCursorMoveCommand third_command;
    ShipTargetCursorMoveCommand fourth_command;
    s32 current;
    s32 column;
    s32 next;
    s32 count;
    s32 mode;
    s32 row;
    s32 direction;
    s32 selected;
    s32 candidate;
    s32 step;
    s8 *party;
    s32 member_count;

    if (state == 0) {
        return;
    }

    count = 0;
    party = (s8 *)ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) {
                break;
            }
        }
    }

    column = state->mode;
    current = state->current;
    next = state->next;

    first_command.row = current;
    first_command.column = column;
    first_command.slot = 1;
    first_command.row_value = -1;
    first_command.value = -1;
    ship_choice_grid_set_slot_and_row(&first_command);

    second_command.row = current;
    second_command.column = column;
    second_command.slot = 3;
    second_command.row_value = -1;
    second_command.value = -1;
    ship_choice_grid_set_slot_and_row(&second_command);

    third_command.row = next;
    third_command.column = column;
    third_command.slot = 1;
    third_command.row_value = -1;
    third_command.value = -1;
    ship_choice_grid_set_slot_and_row(&third_command);

    fourth_command.row = next;
    fourth_command.column = column;
    fourth_command.slot = 3;
    fourth_command.row_value = -1;
    fourth_command.value = -1;
    ship_choice_grid_set_slot_and_row(&fourth_command);

    ship_command_column_replay(state->mode, count);

    row = state->row;
    mode = state->mode;
    current = state->current;
    direction = 0;
    if ((pad_record_table[0]->flags_08 & 1) != 0) {
        direction = -1;
    }
    if ((pad_record_table[0]->flags_08 & 2) != 0) {
        direction++;
    }

    member_count = 0;
    party = (s8 *)ship_party_record();
    if (party != 0) {
        for (member_count = 0; member_count < 4; member_count++) {
            if (party[member_count] < 0) {
                break;
            }
        }
    }

    if (member_count <= 0) {
        selected = current;
    } else {
        selected = current + direction;
        selected = selected > 0 ? selected : 0;
        candidate = member_count - 1;
        if (selected < candidate) candidate = selected;
        step = direction > -1 ? direction : -1;
        step = step < 1 ? step : 1;
        if (step != 0) {
            while (candidate >= 0 && candidate < member_count &&
                   ship_command_row_available(candidate, mode, 4, row, member_count) == 0) {
                candidate += step;
            }
        }
        candidate = candidate > -1 ? candidate : -1;
        selected = member_count;
        if (candidate < selected) selected = candidate;
    }

    if (selected < 0 || selected >= member_count) {
        selected = current;
    }
    if (selected != current) {
        sound_effect_play(0xF, 1, 0);
    }

    state->current = selected;
    state->next = state->current + 1;
    ship_rank_panel_set_selection(state->current);

    mark_current(&final_command, state->current, state->mode);
}

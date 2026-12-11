typedef signed char s8;

typedef struct ShipChoiceGridSetSlotAndRowCommand {
    s8 row;
    s8 column;
    s8 slot;
    s8 value;
    s8 row_value;
} ShipChoiceGridSetSlotAndRowCommand;

extern void ship_choice_grid_set_slot_and_row(ShipChoiceGridSetSlotAndRowCommand *command);
extern void ship_choice_grid_set_cell_value(s8 row, s8 column, unsigned char value);
extern int ship_command_adjust_value_by_pad(int first, int second, int value, int mode);

int ship_command_columns_init_range(int first, int row, int column, int last_row, int mode) {
    ShipChoiceGridSetSlotAndRowCommand fourth_command;
    ShipChoiceGridSetSlotAndRowCommand first_command;
    ShipChoiceGridSetSlotAndRowCommand second_command;
    ShipChoiceGridSetSlotAndRowCommand third_command;
    int result;
    int value;
    int current;

    for (current = row; current <= last_row; current++) {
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
    }

    result = ship_command_adjust_value_by_pad(first, row, last_row, mode);

    third_command.row = row;
    third_command.column = column;
    third_command.slot = 1;
    third_command.row_value = 2;
    third_command.value = 1;
    ship_choice_grid_set_slot_and_row(&third_command);

    switch (result - row) {
    case 0:
        value = 0x12;
        break;
    case 1:
        value = 0x13;
        break;
    case 2:
        value = 0x14;
        break;
    case 3:
        value = 0x15;
        break;
    default:
        value = 0x12;
        break;
    }

    fourth_command.row = row;
    fourth_command.column = column;
    fourth_command.slot = 3;
    fourth_command.row_value = 2;
    fourth_command.value = value;
    ship_choice_grid_set_slot_and_row(&fourth_command);

    {
        int next;
        for (next = row + 1; next <= result; next++) {
            ship_choice_grid_set_cell_value((s8)next, (s8)column, 0);
        }
    }

    return result;
}

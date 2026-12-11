typedef signed char s8;
typedef unsigned char u8;

typedef struct ShipCommandRecordKind4RangeCommand {
    s8 row;
    s8 column;
    s8 slot;
    s8 value;
    s8 row_value;
} ShipCommandRecordKind4RangeCommand;

extern void ship_command_record_placement(
    int first,
    int second,
    int mode,
    int value,
    int first_limit,
    int second_limit
);
extern u8 *ship_party_record(void);
extern void ship_choice_grid_set_slot_and_row(ShipCommandRecordKind4RangeCommand *command);
extern void ship_choice_grid_set_cell_value(s8 row, s8 column, unsigned char value);

void ship_command_record_kind4_range(int first, int second, int value, int mode)
{
    s8 *state;
    int state_mode;
    int valid;
    int command_value;
    ShipCommandRecordKind4RangeCommand mode1_second_command;
    ShipCommandRecordKind4RangeCommand mode2_second_command;
    ShipCommandRecordKind4RangeCommand mode1_first_command;
    ShipCommandRecordKind4RangeCommand mode2_first_command;

    ship_command_record_placement(first, second, 4, value, -1, mode);
    state = (s8 *)(ship_party_record() + 0x238);
    state_mode = 4;
    valid = 0;
    if (state != 0 && value >= 0 && value < 5 &&
        state[value * 0x22 + 0x74] >= 0) {
        valid = 1;
    }
    if (valid != 0) {
        state_mode = state[value * 0x22 + 0x74];
    }

    switch (state_mode) {
    case 1:
        mode1_first_command.row = second;
        mode1_first_command.column = first;
        mode1_first_command.slot = 1;
        mode1_first_command.row_value = 2;
        mode1_first_command.value = 1;
        ship_choice_grid_set_slot_and_row(&mode1_first_command);

        switch (mode - second) {
        case 0:
            command_value = 0x12;
            break;
        case 1:
            command_value = 0x13;
            break;
        case 2:
            command_value = 0x14;
            break;
        case 3:
            command_value = 0x15;
            break;
        default:
            command_value = 0x12;
            break;
        }

        mode1_second_command.row = second;
        mode1_second_command.column = first;
        mode1_second_command.slot = 3;
        mode1_second_command.row_value = 2;
        mode1_second_command.value = command_value;
        ship_choice_grid_set_slot_and_row(&mode1_second_command);

        for (second++; second <= mode; second++) {
            ship_choice_grid_set_cell_value((s8)second, (s8)first, 2);
        }
        break;
    case 2:
        mode2_first_command.row = second;
        mode2_first_command.column = first;
        mode2_first_command.slot = 1;
        mode2_first_command.row_value = 2;
        mode2_first_command.value = 0xD;
        ship_choice_grid_set_slot_and_row(&mode2_first_command);

        mode2_second_command.row = mode;
        mode2_second_command.column = first;
        mode2_second_command.slot = 3;
        mode2_second_command.row_value = 2;
        mode2_second_command.value = 0xC;
        ship_choice_grid_set_slot_and_row(&mode2_second_command);
        break;
    }
}

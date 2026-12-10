typedef signed char s8;
typedef unsigned char u8;

/* One 5-byte entry of the command window: eight slots centred on logical index 4. */
typedef struct Command {
    s8 row;
    s8 column;
    s8 slot;
    s8 value;
    s8 row_value;
} Command;

extern Command ship_command_window[];
extern u8 *ship_party_record(void);
extern void ship_choice_grid_set_slot_and_row(Command *command);
extern void ship_choice_grid_set_cell_value(s8 row, s8 column, u8 mode);

/* Mode byte of party member `value` (4 when the member is invalid). */
static inline int selected_mode(int value) {
    int valid;
    int mode;
    s8 *state;

    state = (s8 *)(ship_party_record() + 0x238);
    mode = 4;
    valid = 0;
    if (state != 0 && value >= 0 && value < 5 && state[value * 0x22 + 0x74] >= 0) {
        valid = 1;
    }
    if (valid) {
        mode = state[value * 0x22 + 0x74];
    }
    return mode;
}

static inline void replay_command(int column, int mode, int limit) {
    int command_value;
    int row;
    Command second;
    Command first;

    switch (mode) {
    case 1:
        if (limit >= 0) {
            switch (limit) {
            case 0: command_value = 0x16; break;
            case 1: command_value = 0x17; break;
            case 2: command_value = 0x18; break;
            default: command_value = 0x16; break;
            }
            first.row = 0;
            first.column = column;
            first.slot = 2;
            first.row_value = 2;
            first.value = command_value;
            ship_choice_grid_set_slot_and_row(&first);
            for (row = 1; row <= limit; row++) {
                ship_choice_grid_set_cell_value((s8)row, (s8)column, 2);
            }
        }
        break;
    case 2:
        if (limit >= 0) {
            second.row = limit;
            second.column = column;
            second.slot = 2;
            second.row_value = 2;
            second.value = 0xC;
            ship_choice_grid_set_slot_and_row(&second);
        }
        break;
    }
}

void ship_command_column_replay(int column, int count) {
    int i;
    int value;
    int mode;
    int limit;

    for (i = -count; i < 0; i++) {
        if (ship_command_window[i + 4].row == 4 && column == ship_command_window[i + 4].column) {
            value = ship_command_window[i + 4].slot;
            mode = selected_mode(value);
            limit = ship_command_window[i + 4].row_value;
            replay_command(column, mode, limit);
        }
    }
}

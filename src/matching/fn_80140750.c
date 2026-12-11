typedef signed char s8;
typedef signed int s32;

typedef struct ShipCommandWindowInitCommand {
    s8 row;
    s8 column;
    s8 slot;
    s8 value;
    s8 row_value;
} ShipCommandWindowInitCommand;

extern void ship_grid_panel_set_mode(s8 mode);
extern void ship_choice_grid_set_slot_and_row(ShipCommandWindowInitCommand *command);
extern void ship_command_window_clear_empty_cells(void);
extern void ship_command_column_replay(s32 index, s32 mode);

void ship_command_window_init(s32 column_count, s32 row_count)
{
    ShipCommandWindowInitCommand command;
    s32 column, index, slot, row;

    ship_grid_panel_set_mode((s8)row_count);
    for (row = 0; row < row_count; row++) {
        for (column = 0; column < column_count; column++) {
            for (slot = 0; slot < 4; slot++) {
                command.row = (s8)column;
                command.column = (s8)row;
                command.slot = (s8)slot;
                command.row_value = -1;
                command.value = -1;
                ship_choice_grid_set_slot_and_row(&command);
            }
        }
    }
    ship_command_window_clear_empty_cells();
    for (index = 0; index < row_count; index++) {
        ship_command_column_replay(index, column_count);
    }
}

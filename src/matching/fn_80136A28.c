typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

extern s8 ship_command_window[];

extern u8 *ship_party_record(void);
extern s32 ship_command_row_available(s32 column, s32 row, s32 kind, s32 value, s32 slot);
extern void ship_choice_grid_set_cell_value(s8 row, s8 column, unsigned char value);
extern void ship_command_window_mark_target_cells(void);

void ship_command_record_placement(s32 row, s32 column, s32 kind, s32 value, s32 extra, s32 last)
{
    s32 slot = 0;
    u8 *state;
    s32 offset;

    state = ship_party_record();
    if (state != 0) {
        for (slot = 0; slot < 4; slot++) {
            if ((s8)state[slot] < 0) {
                break;
            }
        }
    }
    if (ship_command_row_available(column, row, kind, value, slot) != 0) {
        offset = column * 5;
        ship_command_window[offset + 0x14] = kind;
        ship_command_window[offset + 0x15] = row;
        ship_command_window[offset + 0x16] = value;
        ship_command_window[offset + 0x17] = extra;
        ship_command_window[offset + 0x18] = last;
    }
    ship_choice_grid_set_cell_value(column, row, 2);
    ship_command_window_mark_target_cells();
}

typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
extern s8 ship_command_window[];
extern s8 *ship_party_record(void);
extern s32 ship_command_cell_flags(s32 index, s32 mode);
extern void ship_choice_grid_set_slot(s8 row, s8 column, s8 value);
extern void ship_command_window_mark_target_cells(void);
static inline s32 party_count(void)
{
    s32 count = 0;
    s8 *party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) break;
        }
    }
    return count;
}
static inline s32 party_size(void) { return party_count(); }
static inline s32 party_columns(void) { return party_count() * 2; }
static inline void clear_column(s32 column, s32 rows)
{
    s32 row;
    s32 empty;
    s32 value;
    for (row = 0; row <= rows; row++) {
        value = ship_command_cell_flags(column, row);
        empty = 0;
        if ((value & 3) == 0) empty = 1;
        if (empty != 0) ship_choice_grid_set_slot(column, row, -1);
    }
}
static inline void clear_empty_columns(void)
{
    s32 rows;
    s32 column;
    s32 count;
    s32 columns;
    count = party_size();
    columns = party_columns();
    rows = party_count() - 1;
    for (column = 0; column < count; column++) {
        if (ship_command_window[column * 5 + 0x14] == -1) clear_column(column, rows);
    }
    for (; column < columns; column++) clear_column(column, rows);
    ship_command_window_mark_target_cells();
}
void ship_command_window_clear_empty_cells(void) { clear_empty_columns(); }

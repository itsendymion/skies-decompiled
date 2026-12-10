typedef signed char s8;

extern int ship_party_row_cursor_step(
    int current,
    int column,
    int mode,
    int value,
    int limit
);

int ship_option_select_and_navigate(int current, int column, s8 *values, int index) {
    int value = 0x16;
    int in_range = 0;

    if (index >= 0 && index < 6) {
        in_range = 1;
    }

    if (in_range != 0) {
        value = values[index];
    }

    return ship_party_row_cursor_step(current, column, 7, value, 0xE);
}

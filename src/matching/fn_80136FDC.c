typedef signed char s8;

extern void ship_command_record_placement(
    void *first,
    void *second,
    int mode,
    int value,
    int first_limit,
    int second_limit
);

void ship_option_record_placement(void *first, void *second, s8 *values, int index) {
    int value = 0x16;
    int in_range = 0;

    if (index >= 0 && index < 6) {
        in_range = 1;
    }

    if (in_range != 0) {
        value = values[index];
    }

    in_range = 0;
    if (value >= 0 && value < 0x16) {
        in_range = 1;
    }

    if (in_range != 0) {
        ship_command_record_placement(first, second, 7, value, -1, -1);
    }
}

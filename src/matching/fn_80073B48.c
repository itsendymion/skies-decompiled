typedef signed char s8;
typedef signed int s32;

extern void ship_stats_active_selectors(s8 *output);

void battle_crew_active_selectors_ordered(s8 *output) {
    s8 *destination = output;
    s8 table[0x17] = {
        0, 4, 5, 6, 10, 11, 14, 16,
        18, 17, 21, 1, 2, 3, 7, 8,
        9, 12, 13, 15, 19, 20, -1,
    };
    s8 active[0x20];
    s32 table_index;
    s8 active_index;
    s8 output_index;

    table_index = 0;
    output_index = 0;
    ship_stats_active_selectors(active);

    while (table[table_index] >= 0) {
        active_index = 0;
        while (active_index < 0x16) {
            if (active[active_index] < 0) {
                break;
            }
            if (active[active_index] == table[table_index]) {
                destination[output_index] = (s8)table_index;
                output_index += 1;
            }
            active_index += 1;
        }
        table_index += 1;
    }

    destination[output_index] = -1;
}

typedef signed char s8;
typedef signed int s32;

extern s8 party_derived_stats[];
extern s8 game_progress[];

extern s32 flag_425_test(s8 selector);
extern void ship_stats_fill_record(void *configuration, void *state, s8 *selectors);
extern void ship_stats_select_ship(s32 index);
extern void ship_stats_preset_install(s32 index);
extern void ship_stats_select_ship_with_field(s32 index);
extern void ship_stats_load_preset(s32 index);
extern void ship_stats_entry_state_reset(void);

static inline s32 collect_active_selectors(s8 *selectors) {
    s32 selector;
    s32 count;
    s8 *cursor;

    selector = 0;
    cursor = selectors;
    count = selector;
    while ((selector < 0x16) && (count < 0x16)) {
        if (flag_425_test((s8)selector) != 0) {
            *cursor = (s8)selector;
            count += 1;
            cursor += 1;
        }
        selector += 1;
    }
    return count;
}

void ship_stats_setup_dispatch(s32 value) {
    s8 selectors[0x16];

    if (value < 0) {
        ship_stats_entry_state_reset();

        if (selectors != 0) {
            s32 count = collect_active_selectors(selectors);
            while (count < 0x16) {
                selectors[count] = -1;
                count += 1;
            }
        }

        ship_stats_fill_record(
            party_derived_stats + 0x2DC,
            game_progress + 0x1568,
            selectors
        );
    } else {
        switch (value) {
        case 1:
            ship_stats_load_preset(value);
            break;
        case 0:
            ship_stats_select_ship_with_field(value);
            break;
        case 2:
            ship_stats_preset_install(value);
            break;
        case 3:
        case 4:
            ship_stats_select_ship(value);
            break;
        }
    }
}

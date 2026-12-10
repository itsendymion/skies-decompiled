typedef signed char s8;
typedef signed int s32;

extern s32 flag_425_test(s8 selector);
extern void ship_stats_fill_record(void *configuration, void *state, s8 *selectors);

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

void ship_stats_selectors_apply_to(void *configuration, void *state) {
    s8 selectors[0x16];

    if (selectors != 0) {
        s32 count = collect_active_selectors(selectors);
        while (count < 0x16) {
            selectors[count] = -1;
            count += 1;
        }
    }

    ship_stats_fill_record(configuration, state, selectors);
}

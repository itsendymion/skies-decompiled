typedef signed char s8;
typedef signed int s32;

extern s8 game_progress[];

extern s32 flag_425_test(s8 selector);
extern s32 ship_stats_maximum_hp(s8 *state, s8 *selectors);

static inline void collect_active_selectors(s8 *selectors) {
    if (selectors != 0) {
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

        {
            s32 index = count;
            while (index < 0x16) {
                selectors[index] = -1;
                index += 1;
            }
        }
    }
}

void ship_stats_selectors_publish_count(void) {
    s8 selectors[0x16];

    collect_active_selectors(selectors);
    *(s32 *)&game_progress[0x157C] =
        ship_stats_maximum_hp(&game_progress[0x1568], selectors);
}

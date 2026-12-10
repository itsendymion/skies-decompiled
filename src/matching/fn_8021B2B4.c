typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;

extern u8 party_derived_stats[];
extern u8 game_progress[];

extern s32 flag_425_test(s8 selector);
extern void ship_stats_fill_record(void *destination, void *source, void *selectors);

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

void ship_stats_selectors_apply_shared(void) {
    s8 selectors[0x16];

    collect_active_selectors(selectors);
    ship_stats_fill_record(
        party_derived_stats + 0x2DC,
        game_progress + 0x1568,
        selectors
    );
}

typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

extern u8 ship_presets[];
extern u8 party_derived_stats[];
extern u8 game_progress[];

extern void words_copy_block(void *destination, const void *source, s32 size);
extern s32 flag_425_test(s8 selector);
extern void ship_stats_fill_record(void *configuration, void *state, s8 *selectors);
extern void ship_stats_selectors_publish_count(void);

static inline u8 *record_for_index(s32 index) {
    u8 *record;
    s32 valid;

    record = 0;
    valid = (s32)record;
    if ((index >= 0) && (index < 5)) {
        valid = 1;
    }
    if (valid != 0) {
        record = ship_presets + (index * 0x64);
    }
    return record;
}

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

void ship_stats_select_ship(s32 index) {
    s8 selectors[0x16];
    s32 valid;

    valid = 0;
    if ((index >= 0) && (index < 5)) {
        valid = 1;
    }
    if (valid == 0) {
        return;
    }

    {
        u8 *record = record_for_index(index);
        u8 *state = game_progress + 0x1568;

        state[0] = (u8)index;
        if ((state != 0) && (record != 0)) {
            words_copy_block(state + 2, record, 0x11);
            game_progress[0x157A] = 0;
        }

        ship_stats_selectors_publish_count();
        collect_active_selectors(selectors);
        ship_stats_fill_record(party_derived_stats + 0x2DC, state, selectors);
    }
}

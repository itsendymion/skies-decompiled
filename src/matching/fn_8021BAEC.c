typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

extern u8 ship_presets[];
extern u8 party_derived_stats[];
extern u8 game_progress[];

extern void words_copy_block(void *destination, const void *source, s32 size);
extern s32 flag_425_test(s8 selector);
extern void inventory_add_item(s16 value);
extern void ship_stats_fill_record(void *configuration, void *state, s8 *selectors);
extern void ship_stats_selectors_publish_count(void);

static inline u8 *record_for_index(s32 index) {
    u8 *record = 0;
    s32 valid = 0;

    if ((index >= 0) && (index < 5)) {
        valid = 1;
    }
    if (valid != 0) {
        record = ship_presets + (index * 0x64);
    }
    return record;
}

static inline s32 collect_active_selectors(s8 *selectors) {
    s32 selector;
    s8 *cursor;
    s32 count;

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

static inline void apply_value(u8 *state, s32 slot, s16 value,
                               s32 count, s32 minimum, s32 maximum) {
    s32 valid;
    if (state != 0) {
        valid = 0;
        if (slot >= 0 && slot < count) valid = 1;
        if (valid != 0) {
            valid = 0;
            if (value >= minimum && value <= maximum) valid = 1;
            if (valid != 0) {
                *(s16 *)(game_progress + 0x1580 + slot * 2) = value;
                inventory_add_item(value);
            }
        }
    }
}

static inline void apply_party_values(u8 *state, u8 *record) {
    s32 i;

    if (state != 0 && record != 0) {
        for (i = 0; i < 5; i++) {
            apply_value(state, i, *(s16 *)(record + 0x30 + i * 2), 5, 0x190, 0x1B7);
        }
    }
}

static inline void apply_reserve_values(u8 *state, u8 *record) {
    s32 i;

    if (state != 0 && record != 0) {
        for (i = 0; i < 3; i++) {
            apply_value(state, i, *(s16 *)(record + 0x3A + i * 2), 3, 0x1B8, 0x1DF);
        }
    }
}

void ship_stats_load_preset(s32 index) {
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

        game_progress[0x1569] = 0;
        state[0] = (u8)index;
        if ((state != 0) && (record != 0)) {
            words_copy_block(state + 2, record, 0x11);
            game_progress[0x157A] = 0;
        }

        apply_party_values(state, record);
        apply_reserve_values(state, record);

        ship_stats_selectors_publish_count();
        if (selectors != 0) {
            s32 count = collect_active_selectors(selectors);
            while (count < 0x16) {
                selectors[count] = -1;
                count += 1;
            }
        }
        ship_stats_fill_record(party_derived_stats + 0x2DC, state, selectors);
    }
}

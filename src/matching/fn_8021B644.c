typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

extern u8 ship_presets[];
extern u8 party_derived_stats[];
extern u8 game_progress[];

extern void words_copy_block(void *destination, const void *source, s32 size);
extern s32 flag_425_test(s8 selector);
extern void inventory_take_item(s32 value);
extern void inventory_add_item(s16 value);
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

static inline void apply_primary_values(u8 *record, u8 *state) {
    s32 slot;
    s32 valid;
    s16 value;
    for (slot = 0; slot < 5; slot++) {
        value = *(s16 *)(record + 0x30 + slot * 2);
        if (state != 0) {
            valid = 0;
            if ((slot >= 0) && (slot < 5)) {
                valid = 1;
            }
            if (valid != 0) {
                valid = 0;
                if ((value >= 0x190) && (value <= 0x1B7)) {
                    valid = 1;
                }
                if (valid != 0) {
                    *(s16 *)(game_progress + 0x1580 + slot * 2) = value;
                    inventory_add_item(value);
                }
            }
        }
    }
}

/*
 * Ship items (0x1B8..0x1DF) from record +0x3A. Retail stores them at
 * +0x1580 + 2*slot, over ship-part slots 0..2, not the item slots at +0x158A.
 */
static inline void apply_secondary_values(u8 *record, u8 *state) {
    s32 slot;
    s32 valid;
    s16 value;
    for (slot = 0; slot < 3; slot++) {
        value = *(s16 *)(record + 0x3A + slot * 2);
        if (state != 0) {
            valid = 0;
            if ((slot >= 0) && (slot < 3)) {
                valid = 1;
            }
            if (valid != 0) {
                valid = 0;
                if ((value >= 0x1B8) && (value <= 0x1DF)) {
                    valid = 1;
                }
                if (valid != 0) {
                    /* The part-slot slip described above is latent: every
                       preset holds -1 at +0x3A, so nothing is stored. */
                    *(s16 *)(game_progress + 0x1580 + slot * 2) = value;
                    inventory_add_item(value);
                }
            }
        }
    }
}

/*
 * Loads ship preset `index` (0..4, 0x64-byte records at ship_presets) into
 * the ship state at game_progress+0x1568, re-announces its parts and items,
 * and recomputes the ship stats record at party_derived_stats+0x2DC.
 */
void ship_stats_preset_install(s32 index) {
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
        /* +0x1568 ship id; the record's 0x11-byte name goes to +0x156A. */
        state[0] = (u8)index;
        if ((state != 0) && (record != 0)) {
            words_copy_block(state + 2, record, 0x11);
            game_progress[0x157A] = 0;
        }
        if (state != 0) {
            /* Five ship-part slots. */
            *(s16 *)(game_progress + 0x1580) = -1;
            *(s16 *)(game_progress + 0x1582) = -1;
            *(s16 *)(game_progress + 0x1584) = -1;
            *(s16 *)(game_progress + 0x1586) = -1;
            *(s16 *)(game_progress + 0x1588) = -1;
        }
        if (state != 0) {
            /* Three ship-item slots. */
            *(s16 *)(game_progress + 0x158A) = -1;
            *(s16 *)(game_progress + 0x158C) = -1;
            *(s16 *)(game_progress + 0x158E) = -1;
        }
        /* 0x1AE is a ship-part id; the reason for this call is unknown. */
        inventory_take_item(0x1AE);
        if ((state != 0) && (record != 0)) {
            apply_primary_values(record, state);
        }
        if ((state != 0) && (record != 0)) {
            apply_secondary_values(record, state);
        }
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

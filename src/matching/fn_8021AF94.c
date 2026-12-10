typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned char u8;

typedef struct Item {
    short first, second;
    s8 a, b;
} Item;

typedef struct Stats {
    int value;
    short a, b, c;
    short channels[6];
    short d, e, f, g;
    unsigned short pad1E;
    int h;
    Item items[5];
} Stats;

extern u8 ship_presets[];
extern int ship_stats_maximum_hp(s8 *, void *);
extern int ship_stats_value_bonus_kind2(s8 *, void *);
extern int ship_stats_value_bonus_kind3(s8 *, void *);
extern int ship_stats_value_bonus_kind4(s8 *, void *);
extern int ship_stats_channel_value(s8 *, void *, int);
extern int ship_stats_value_bonus_kind6(s8 *, void *);
extern int ship_stats_value_with_context(s8 *, void *);
extern void ship_stats_weapon_slot_fill(Item *, s16 *, s8 *, int);

static inline s32 ship_stats_value_18_capped_99(s8 *arg0, void *arg1) {
    s32 result = 0;

    if ((arg0 != 0) && (arg1 != 0)) {
        u8 *record;
        s32 valid;
        s32 index = arg0[0];

        record = (u8 *)result;
        valid = result;
        if ((index >= 0) && (index < 5)) {
            valid = 1;
        }
        if (valid != 0) {
            record = ship_presets + (index * 0x64);
        }
        if (record != 0) {
            s32 value = *(s16 *)(record + 0x18);
            value += arg0[1] * *(s16 *)(record + 0x4C);
            result = 99;
            if (value < 99) {
                result = value;
            }
        }
    }

    return result;
}

static inline s32 ship_stats_value_1a_capped_99(s8 *arg0, void *arg1) {
    s32 result = 0;

    if ((arg0 != 0) && (arg1 != 0)) {
        u8 *record;
        s32 valid;
        s32 index = arg0[0];

        record = (u8 *)result;
        valid = result;
        if ((index >= 0) && (index < 5)) {
            valid = 1;
        }
        if (valid != 0) {
            record = ship_presets + (index * 0x64);
        }
        if (record != 0) {
            s32 value = *(s16 *)(record + 0x1A);
            value += arg0[1] * *(s16 *)(record + 0x4E);
            result = 99;
            if (value < 99) {
                result = value;
            }
        }
    }

    return result;
}

/* Reserved getter: validates the ship id but always yields 0 (retail). */
static inline int reserved_value(s8 *ship, void *selectors) {
    int result = 0;

    if (ship && selectors) {
        int index = ship[0];
        int valid = 0;

        if (index >= 0 && index < 5) {
            valid = 1;
        }
        if (valid) {
            result = 0;
        }
    }
    return result;
}
static inline void collect_items(Item *items, s8 *ship, void *selectors) {
    int i;

    if (items && ship) {
        for (i = 0; i < 5; ++i) {
            ship_stats_weapon_slot_fill(&items[i], (s16 *)ship, selectors, i);
        }
    }
}
void ship_stats_fill_record(Stats *stats, s8 *ship, void *selectors) {
    int i;

    stats->value = ship_stats_maximum_hp(ship, selectors);
    stats->a = ship_stats_value_bonus_kind2(ship, selectors);
    stats->b = ship_stats_value_bonus_kind3(ship, selectors);
    stats->c = ship_stats_value_bonus_kind4(ship, selectors);
    for (i = 0; i < 6; ++i) {
        stats->channels[i] = ship_stats_channel_value(ship, selectors, i);
    }
    stats->d = ship_stats_value_18_capped_99(ship, selectors);
    stats->e = ship_stats_value_1a_capped_99(ship, selectors);
    stats->f = ship_stats_value_bonus_kind6(ship, selectors);
    stats->g = reserved_value(ship, selectors);
    stats->h = ship_stats_value_with_context(ship, selectors);
    collect_items(stats->items, ship, selectors);
}

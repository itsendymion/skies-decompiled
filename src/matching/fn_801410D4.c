typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

/* Caller-side view: the party stats bytes read below are signed. */
extern s8 *ship_party_record(void);

static inline int valid_flag(int index) {
    int valid;

    valid = 0;
    if (index >= 0 && index < 22) {
        valid = 1;
    }
    return valid;
}

static inline int flag_enabled(int index) {
    int result;
    s8 *stats;

    result = 0;
    stats = ship_party_record() + 0x238;
    if (stats != 0 && valid_flag(index)) {
        result = (*(u32 *)(stats + 0x58) & (1u << index)) != 0;
    }
    return result;
}

static inline int count_flags(void) {
    int count;
    int i;

    count = 0;
    for (i = 0; i < 22; i++) {
        if (flag_enabled(i)) {
            count++;
        }
    }
    return count;
}

static inline int has_flags(void) {
    int result;
    s8 *stats;

    result = 0;
    stats = ship_party_record() + 0x238;
    if (stats != 0 && stats[0x11] >= 2) {
        if (count_flags() > 0) {
            result = 1;
        }
    }
    return result;
}

static inline int valid_special(s8 *stats) {
    int valid;

    valid = 0;
    if (stats != 0 && stats[0xFC] >= 0) {
        valid = 1;
    }
    return valid;
}

static inline int special_kind(void) {
    int kind;
    s8 *stats;

    stats = ship_party_record() + 0x238;
    kind = 4;
    if (valid_special(stats)) {
        kind = stats[0xFC];
    }
    return kind;
}

static inline int is_special(void) {
    int result;

    result = 0;
    if (valid_special(ship_party_record() + 0x238)) {
        if (special_kind() == 3) {
            result = 1;
        }
    }
    return result;
}

/* Highest selectable row: 7 with any unlocked flag, 6 for special kind 3, else 5. */
static inline int maximum_selection(void) {
    if (has_flags()) {
        return 7;
    }
    if (is_special()) {
        return 6;
    }
    return 5;
}

/* Moves a list cursor: step is clamped to -1..1, the row to 0..maximum; at row 6 (the
 * optional flag row) the step is applied once more unless the special kind is 3. */
s32 ship_command_list_clamp_cursor(s32 count, s32 step)
{
    s32 limit;
    s32 clamped;

    limit = maximum_selection();
    clamped = step > -1 ? step : -1;
    step = clamped < 1 ? clamped : 1;
    clamped = count > 0 ? count : 0;
    count = clamped < limit ? clamped : limit;
    if (step != 0 && count == 6 && !is_special()) {
        count += step;
    }
    clamped = count > 0 ? count : 0;
    return clamped < limit ? clamped : limit;
}

typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

extern s8 ship_command_window[40];
extern s8 *ship_party_record(void);

static inline s32 valid_member(s8 *stats, s32 member) {
    s32 valid = 0;
    if (stats != 0 && member >= 0 && member < 5 && stats[member * 0x22 + 0x74] >= 0)
        valid = 1;
    return valid;
}

static inline s32 member_level(s32 member) {
    s32 found;
    s32 level;
    s8 *stats;
    stats = ship_party_record() + 0x238;
    level = 4;
    found = valid_member(stats, member);
    if (found != 0) level = stats[member * 0x22 + 0x74];
    return level;
}

/* Accepted ship_command_slot_clear body: clear slot `slot` (-4..3) to -1. */
static inline void clear_slot(s32 arg0) {
    s32 offset;
    s32 value;

    if (arg0 < -4) {
        return;
    }

    if (arg0 >= 4) {
        return;
    }

    offset = arg0 * 5;
    value = -1;
    ship_command_window[offset + 0x14] = value;
    ship_command_window[offset + 0x15] = value;
    ship_command_window[offset + 0x16] = value;
    ship_command_window[offset + 0x17] = value;
    ship_command_window[offset + 0x18] = value;
}

/* Copy the 5-byte slot `index` (0..3) into slot `target` (-4..-1) and shift its
   last field by `delta` unless it is unset (-1). */
static inline void move_slot(s32 index, s32 target, s32 delta) {
    s32 from;
    s32 to;
    s8 *count;
    s8 *source;
    s8 *destination;

    if (index >= 0 && index < 4 && target >= -4 && target < 0) {
        from = (index + 4) * 5;
        to = (target + 4) * 5;
        source = &ship_command_window[from];
        destination = &ship_command_window[to];
        *(u32 *)destination = *(u32 *)source;
        destination[4] = source[4];
        count = destination + 4;
        if (destination[4] != -1) {
            *count += delta;
        }
    }
}

void ship_party_slot_move_to_reserve(s32 index, s32 target)
{
    s32 member;
    s32 level;
    s32 delta;

    if (index >= 0 && index < 4 && target >= -4 && target < 0) {
        if (ship_command_window[0x14 + index * 5] != 4) {
            clear_slot(target);
        } else {
            member = ship_command_window[0x16 + index * 5];
            level = member_level(member);
            delta = target - index;
            if (ship_command_window[0x18 + index * 5] == -1 ||
                ship_command_window[0x18 + index * 5] - delta < 0 ||
                (level != 1 && level != 2)) {
                clear_slot(target);
            } else {
                move_slot(index, target, delta);
            }
        }
    }
}

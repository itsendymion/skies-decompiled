typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
extern s8 ship_command_window[40];
extern s8 *ship_party_record(void);
extern s32 ship_command_row_level_rules(s32, s32, s32);
typedef struct PartyEntry { s16 kind; s16 value; } PartyEntry;
extern PartyEntry *ship_weighted_record_slot_base(void);
static inline s32 valid_member(s8 *stats, s32 member) {
    s32 valid = 0;
    if (stats != 0 && member >= 0 && member < 5 && stats[member * 0x22 + 0x74] >= 0)
        valid = 1;
    return valid;
}
static inline s32 party_count(void) {
    s32 count = 0;
    s8 *party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) break;
        }
    }
    return count;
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
static inline s32 find_member(s32 first, s32 last, s32 member) {
    s32 result = -1;
    if (first >= -4 && last < 4) {
        for (result = first; result <= last; result++) {
            if (ship_command_window[0x14 + result * 5] == 4 &&
                member == ship_command_window[0x16 + result * 5]) break;
        }
    }
    return result;
}
static inline s32 already_used(s32 member) {
    s32 used = 1;
    s32 count = party_count();
    s32 index = -1;
    if (count > 0 && count <= 4) index = find_member(0, count - 1, member);
    if (index >= 0 && index == count) used = 0;
    return used;
}
static inline s32 previous_use(s32 count, s32 member) {
    s32 index = 0;
    if (count > 0 && count <= 4) index = find_member(-count, -1, member);
    return index;
}
static inline s32 is_second_kind(s32 index) {
    s32 found = 0;
    s32 count = party_count();
    if (index >= 0 && index < count && ship_weighted_record_slot_base()[index].kind == 2) found = 1;
    return found;
}
s32 ship_command_row_available(s32 target, s32 row, s32 kind, s32 member, s32 count) {
    s32 result = 0;
    if (target >= 0 && target < count && ship_command_window[0x14 + target * 5] < 0 &&
        (ship_command_row_level_rules(target, row, count) & 4) == 0) {
        if (kind != 4) {
            result = 1;
        } else if (valid_member(ship_party_record() + 0x238, member) && !already_used(member)) {
            switch (member_level(member)) {
            case 1: {
                s32 index = previous_use(count, member);
                if (index < 0 && target <= ship_command_window[0x18 + index * 5]) break;
                result = 1;
                break;
            }
            case 3:
                if (is_second_kind(target)) result = 1;
                break;
            default:
                result = 1;
                break;
            }
        }
    }
    return result;
}

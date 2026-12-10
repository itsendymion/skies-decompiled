typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
extern u8 event_flag_bits[];
extern s8 *ship_party_record(void);
extern s32 ship_command_row_available(s32,s32,s32,s32,s32);
extern s32 ship_slots_either_positive(void);
extern s32 ship_value_meets_threshold(s32);
extern s32 ship_skill_collect_learned_sorted(u8 *,s8 *,s32);
extern void ship_command_wheel_set_mask(s32);
static inline s32 first_available(s32 row) {
    s32 found = 0;
    if ((*(u32 *)(event_flag_bits + 0xFC) & 0x80000000U) == 0 &&
        row >= 0 && row < 4) {
        s8 *party = ship_party_record();
        if (party[row] == 0) found = 1;
    }
    return found;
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
static inline s32 find_target(s32 row, s32 count) {
    s32 index = 0;
    s32 result;
    while (index >= 0 && index < count && !ship_command_row_available(index,row,3,0,count)) index++;
    result = index > -1 ? index : -1;
    result = result < count ? result : count;
    if (result < 0 || result >= count) result = -1;
    return result;
}
static inline s32 target_available(s32 row) {
    s32 found = 0;
    s32 count = party_count();
    if (find_target(row,count) >= 0) found = 1;
    return found;
}
static inline s32 valid_selection(s32 selection) {
    s32 found = 0;
    if (selection >= 0) found = 1;
    return found;
}
static inline s8 *row_record(s32 row) {
    s8 *record = 0;
    if (row >= 0 && row < 4) record = ship_party_record() + row * 0x1C + 0x1C6;
    return record;
}
static inline s32 has_skill(s32 row) {
    u8 indices[6];
    s32 found = 0;
    s8 *record = row_record(row);
    s32 kind;
    if (record != 0) {
        for (kind = 0; kind < 6; kind++) {
            if (ship_skill_collect_learned_sorted(indices,record,kind) > 0) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
static inline s32 row_resource(s32 row) {
    s32 value = 0;
    s8 *record = row_record(row);
    if (record != 0) value = record[0xE];
    return value;
}
void ship_command_availability_mask(s32 row, s32 selection) {
    u32 mask = 0xFF;
    if (!first_available(row)) mask &= ~1U;
    if (!target_available(row)) {
        mask &= ~0xFEU;
    } else {
        if (!ship_slots_either_positive()) mask &= ~2U;
        if (!valid_selection(selection)) mask &= ~4U;
        if (!has_skill(row) || row_resource(row) < 1) mask &= ~0x10U;
        if (!ship_value_meets_threshold(selection)) mask &= ~0x40U;
    }
    ship_command_wheel_set_mask((s8)mask);
}

typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef struct Entry {
    u8 unknown[0x17];
    s8 value;
    u8 tail[0xC];
} Entry;
extern Entry crew_records[];
extern s32 ship_option_can_choose(s8 *, s32, s32);
extern void ship_battle_list_copy_row_entries(Entry **), ship_battle_list_copy_row_values(s8 *), ship_battle_list_copy_row_icons(s8 *);
extern void ship_battle_list_set_row_mask(s32), ship_battle_list_set_byte_08(s32);
static inline void initialize(Entry **entries, s8 *values, s8 *types, s8 *flags) {
    s32 i;
    if (entries == 0)
        return;
    if (values == 0)
        return;
    if (types == 0)
        return;
    if (flags == 0)
        return;
    for (i = 0; i < 6; i++) {
        entries[i] = 0;
        values[i] = -1;
        types[i] = -1;
        flags[i] = 0;
    }
}
static inline s32 get_slot(s8 *slots, s32 index) {
    s32 result = 22;
    s32 valid = index >= 0 && index < 6;
    if (valid)
        result = slots[index];
    return result;
}
static inline s32 valid_entry(s32 index) { return index >= 0 && index < 22; }
static inline s32 get_value(Entry *entry) {
    s32 value = 100;
    if (entry)
        value = entry->value;
    return value;
}
static inline s32 get_mask(s8 *flags) {
    s32 mask = 0;
    s32 i;
    if (flags != 0) {
        for (i = 5; i >= 0; i--) {
            mask <<= 1;
            mask |= flags[i];
        }
    }
    return mask;
}
void ship_option_page_publish(s32 context, s8 page, s8 *slots) {
    Entry *entries[6];
    s8 values[6];
    s8 types[6];
    s8 flags[6];
    s32 i, mask;
    Entry *table = crew_records;
    initialize(entries, values, types, flags);
    for (i = 0; i < 6; i++) {
        s32 index = get_slot(slots, i);
        if (valid_entry(index)) {
            Entry *entry = &table[index];
            entries[i] = entry;
            values[i] = get_value(entry);
            types[i] = 12;
            flags[i] = ship_option_can_choose(slots, i, context) != 0;
        }
    }
    mask = get_mask(flags);
    ship_battle_list_copy_row_entries(entries);
    ship_battle_list_copy_row_values(values);
    ship_battle_list_copy_row_icons(types);
    ship_battle_list_set_row_mask((s8)mask);
    ship_battle_list_set_byte_08(page);
}

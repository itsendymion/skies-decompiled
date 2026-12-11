typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipSkillMenuBuildRowsEntry {
    u8 unknown[0x11];
    s8 value;
    u8 pad_12[2];
    u8 flag_14;
    s8 kind_15;
    u8 pad_16[0x12];
    s8 level_28;
    u8 tail[0x7];
} ShipSkillMenuBuildRowsEntry;

typedef struct ShipSkillMenuBuildRowsSlot {
    s16 id;
    s8 count;
    u8 pad_3;
} ShipSkillMenuBuildRowsSlot;

extern ShipSkillMenuBuildRowsEntry magic_records[];
extern u8 *ship_party_record(void);
extern int ship_state_validate_six(int value);
extern void ship_battle_list_copy_row_entries(ShipSkillMenuBuildRowsEntry **), ship_battle_list_copy_row_values(s8 *), ship_battle_list_copy_row_icons(s8 *);
extern void ship_battle_list_set_row_mask(s32);

static inline void initialize(ShipSkillMenuBuildRowsEntry **entries, s8 *levels, s8 *values, s8 *flags) {
    s32 i;
    if (entries == 0)
        return;
    if (levels == 0)
        return;
    if (values == 0)
        return;
    if (flags == 0)
        return;
    for (i = 0; i < 6; i++) {
        entries[i] = 0;
        levels[i] = -1;
        values[i] = -1;
        flags[i] = 0;
    }
}

static inline s32 get_slot(s8 *slots, s32 index) {
    s32 result = 0x24;
    s32 valid = index >= 0 && index < 6;
    if (valid)
        result = slots[index];
    return result;
}

static inline s32 valid_entry(s32 index) { return index >= 0 && index < 0x24; }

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

static inline ShipSkillMenuBuildRowsSlot *get_items(void) {
    ShipSkillMenuBuildRowsSlot *items = 0;
    u8 *base = ship_party_record();
    if (base != 0) items = (ShipSkillMenuBuildRowsSlot *)(base + 0x14E);
    return items;
}

static inline s32 has_special(void) {
    s32 found = 0;
    ShipSkillMenuBuildRowsSlot *items = get_items();
    s32 i;
    if (items != 0) {
        for (i = 0; i < 30; i++) {
            if (items[i].id == 0x1FD && items[i].count > 0) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

static inline s32 valid_item(s32 index) {
    s32 valid = 0;
    if (index >= 0 && index < 0x24) valid = 1;
    return valid;
}

static inline s32 allowed_entry(ShipSkillMenuBuildRowsEntry *entries, s32 index) {
    s32 enabled = 0;
    if (valid_item(index)) {
        if (entries[index].flag_14 & 1) enabled = 1;
    }
    return enabled;
}

static inline s32 blocked_kind(ShipSkillMenuBuildRowsEntry *entries, s32 index) {
    s32 blocked = 0;
    switch (entries[index].kind_15) {
    case 0:
    case 12:
    case 26:
        blocked = 1;
        break;
    }
    return blocked;
}

static inline s32 usable_entry(s32 index, s32 special) {
    s32 usable = 0;
    ShipSkillMenuBuildRowsEntry *entries = magic_records;
    if (allowed_entry(entries, index)) {
        if (special != 0 || blocked_kind(entries, index) == 0) {
            usable = 1;
        }
    }
    return usable;
}

void ship_skill_menu_build_rows(s32 context, s32 sign, s8 *slots) {
    s32 i;
    ShipSkillMenuBuildRowsEntry *entries[6];
    s8 levels[6];
    s8 values[6];
    s8 flags[6];
    s32 mask;
    ShipSkillMenuBuildRowsEntry *table = magic_records;
    s32 special = has_special();
    initialize(entries, levels, values, flags);
    for (i = 0; i < 6; i++) {
        s32 index = get_slot(slots, i);
        if (valid_entry(index)) {
            entries[i] = &table[index];
            values[i] = ship_state_validate_six(table[index].value);
            if (usable_entry(index, special) != 0) {
                levels[i] = table[index].level_28;
                flags[i] = levels[i] <= sign;
            }
        }
    }
    mask = get_mask(flags);
    ship_battle_list_copy_row_entries(entries);
    ship_battle_list_copy_row_values(levels);
    ship_battle_list_copy_row_icons(values);
    ship_battle_list_set_row_mask((s8)mask);
}

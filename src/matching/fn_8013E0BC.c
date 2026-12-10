typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef struct Item {
    s16 id;
    s8 count;
    u8 other;
} Item;
typedef struct Descriptor {
    u8 unknown[0x11];
    u8 flags;
    u8 tail[0x12];
} Descriptor;
extern s8 *ship_party_record(void);
extern s8 ship_command_window[];
extern Descriptor ship_item_records[], item_records[];
static inline s32 party_count(void) {
    s32 count = 0;
    s8 *party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++)
            if (party[count] < 0)
                break;
    }
    return count;
}
static inline s32 available(s32 mode, Item *items, s32 index) {
    s32 count = 0;
    if (items != 0) {
        s32 party = party_count();
        s32 category = -1;
        s32 i;
        switch (mode) {
        case 0:
            category = 1;
            break;
        case 1:
            category = 2;
            break;
        }
        if (party > 0 && party <= 4 && category != -1) {
            for (i = 0; i < party; i++) {
                if (ship_command_window[0x14 + i * 5] == category &&
                    ship_command_window[0x16 + i * 5] == index)
                    count++;
            }
        }
        count = items[index].count - count;
    }
    return count;
}
static inline void initialize(Descriptor **entries, s8 *values, s8 *types, s8 *flags) {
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
extern s32 ship_item_usable_index(s32 mode, Item *items, s32 index);
extern s32 ship_item_page_count(s32 mode);
extern void ship_battle_list_copy_row_entries(Descriptor **);
extern void ship_battle_list_copy_row_values(s8 *);
extern void ship_battle_list_copy_row_icons(s8 *);
extern void ship_battle_list_set_row_mask(s32);
extern void ship_battle_list_set_flag_07(s32);
extern void ship_battle_list_set_byte_08(s32);
static inline Item *get_items(s32 mode) {
    Item *items = 0;
    s8 *base;
    switch (mode) {
    case 0:
        base = ship_party_record();
        if (base != 0) items = (Item *)(base + 0x14E);
        break;
    case 1:
        base = ship_party_record();
        if (base != 0) items = (Item *)(base + 0xE);
        break;
    }
    return items;
}
static inline s32 get_type(s32 mode) {
    s32 type = -1;
    switch (mode) {
    case 0: type = 6; break;
    case 1: type = 7; break;
    }
    return type;
}
void ship_item_menu_build_rows(s32 mode, s8 page, s8 *slots) {
    Descriptor *entries[6];
    s8 amounts[6];
    s8 types[6];
    s8 flags[6];
    Item *items;
    s32 i, mask;
    initialize(entries, amounts, types, flags);
    items = get_items(mode);
    if (items != 0) {
        for (i = 0; i < 6; i++) {
            s32 index = slots[i];
            s32 id = ship_item_usable_index(mode, items, index);
            if (id >= 0) {
                switch (mode) {
                case 0: entries[i] = &ship_item_records[id - 0x1E0]; break;
                case 1: entries[i] = &item_records[id - 0xF0]; break;
                }
                types[i] = get_type(mode);
                amounts[i] = available(mode, items, index);
                flags[i] = 1;
            }
        }
    }
    mask = get_mask(flags);
    ship_battle_list_copy_row_entries(entries);
    ship_battle_list_copy_row_values(amounts);
    ship_battle_list_copy_row_icons(types);
    ship_battle_list_set_row_mask((s8)mask);
    ship_battle_list_set_flag_07((s8)ship_item_page_count(mode));
    ship_battle_list_set_byte_08(page);
}

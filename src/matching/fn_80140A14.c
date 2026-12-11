typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipPartyColumnOpenPageMenu {
    u8 pad_00[2];
    s8 column_02;
    u8 pad_03[0x13];
    s16 sound_16;
} ShipPartyColumnOpenPageMenu;

typedef struct ShipPartyColumnOpenPageItems {
    s32 first;
    s32 second;
    s32 third;
} ShipPartyColumnOpenPageItems;

/* Caller-side view: the party stats bytes read below are signed. */
extern s8 *ship_party_record(void);
extern void ship_status_gauge_set_maximum(s32 value);
extern void ship_status_gauge_set_current(s32 value);
extern void ship_status_gauge_set_target(s32 value);
extern void ship_status_hud_set_state(s32 value);
extern void ship_status_hud_set_hide(s32 value);
extern void ship_command_wheel_set_mode(u8 value);
extern void ship_command_wheel_reset(void);
/* Caller-side views: retail sign-extends these flag arguments (accepted callees take int). */
extern void ship_command_wheel_set_entry7_enable(s8 value);
extern void ship_command_wheel_set_entry6_enable(s8 value);
extern void ship_command_wheel_set_entry6_variant(s8 value);
extern void ship_command_availability_mask(s32 row, s32 selection);
extern void ship_command_wheel_set_hidden(s32 value);
extern void ship_battle_list_set_hidden(s32 value);
extern void ship_name_caption_set_hidden(s32 value);
extern void ship_command_menu_open_at_first_free(s32 kind);
extern void ship_menu_panel_set_byte_02(u8 value);
extern void ship_menu_panel_set_byte_04(u8 value);
extern void ship_menu_panel_set_word2(s32 value);
extern void ship_menu_panel_set_word3(s32 value);
extern void ship_menu_panel_set_word4(s32 value);
extern void ship_menu_panel_set_word5(s32 value);
extern void ship_menu_panel_set_stats_record(s32 value);
extern s32 ship_status_counter_positive(s32 mode, s32 index, s32 kind);
extern void ship_menu_panel_store_item_codes(ShipPartyColumnOpenPageItems *items);
extern void ship_menu_panel_set_step(u8 value);
extern void ship_menu_panel_set_hidden(u8 value);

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

static inline int members_ready(int ok) {
    s8 *stats;

    stats = ship_party_record() + 0x238;
    if (stats != 0 && stats[0x11] >= 2) {
        ok = 1;
    }
    return ok;
}

static inline int multiple_members(void) {
    int result;

    result = 0;
    if (members_ready(result)) {
        result = 1;
    }
    return result;
}

static inline void fill_items(ShipPartyColumnOpenPageItems *items)
{
    if (items != 0) {
        items->first = -1;
        items->second = -1;
        items->third = -1;
        if (ship_status_counter_positive(0, 0, 3) != 0) {
            items->first = 0;
        }
        if (ship_status_counter_positive(0, 0, 8) != 0) {
            items->first = 1;
        }
        if (ship_status_counter_positive(0, 0, 2) != 0) {
            items->second = 2;
        }
        if (ship_status_counter_positive(0, 0, 0xC) != 0) {
            items->third = 3;
        }
    }
}

void ship_party_column_open_page(ShipPartyColumnOpenPageMenu *menu)
{
    s8 *state;
    s32 column;
    s32 sound;
    s32 offset;
    ShipPartyColumnOpenPageItems items;

    state = (s8 *)ship_party_record();
    column = menu->column_02;
    sound = menu->sound_16;
    ship_status_gauge_set_maximum(*(s16 *)(state + 6));
    ship_status_gauge_set_current(sound);
    ship_status_gauge_set_target(sound);
    ship_status_hud_set_state(1);
    ship_status_hud_set_hide(0);
    ship_command_wheel_set_mode(0);
    ship_command_wheel_reset();
    ship_command_wheel_set_entry7_enable(has_flags());

    ship_command_wheel_set_entry6_enable(is_special());
    ship_command_wheel_set_entry6_variant(multiple_members());
    ship_command_availability_mask(column, sound);
    ship_command_wheel_set_hidden(0);
    ship_battle_list_set_hidden(1);
    ship_name_caption_set_hidden(1);
    ship_command_menu_open_at_first_free(column);
    offset = column * 0x1C;
    ship_menu_panel_set_byte_02(state[offset + 0x1D1]);
    ship_menu_panel_set_byte_04(state[offset + 0x1D2]);
    ship_menu_panel_set_word2(state[offset + 0x1D4]);
    ship_menu_panel_set_word3(state[offset + 0x1D3]);
    ship_menu_panel_set_word4(*(s32 *)(state + 0x250));
    ship_menu_panel_set_word5(*(s32 *)(state + 0x24C));
    ship_menu_panel_set_stats_record((s32)(state + 0x238));
    fill_items(&items);
    ship_menu_panel_store_item_codes(&items);
    ship_menu_panel_set_step(0x11);
    ship_menu_panel_set_hidden(0);
}

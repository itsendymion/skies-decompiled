/* ship_command_entry_menu: per-frame update of the ship-battle command entry menu. Each
 * party member in turn picks a command for the current round; `state_00`
 * selects the phase (set-up, waiting for the member list, command choice, the
 * per-command sub-menu through ship_command_page_handlers/lbl_802E5BE0, three message boxes
 * and the hand-over to the round display). Several phases fall through.
 *
 * The helpers below follow the layering retail's register assignment shows:
 * the row count, the list-ready test, the status display's member, the item
 * count and the cannon message are used directly by the state switch, while
 * the party count, the slot placement, the point total and the target, guard,
 * point and item tests sit one call level further down (behind the negated
 * tests, the bound-argument forms and the null guard).
 */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipCommandEntryMenuTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0A];
    void *list_24;
    void *entry_28;
} ShipCommandEntryMenuTask;

typedef struct ShipCommandEntryMenuMenu {
    s8 state_00;
    u8 pad_01;
    s8 member_02;
    s8 command_03;
    s8 page_04;
    s8 page_05;
    s8 page_06;
    s8 page_07;
    s8 page_08;
    s8 page_09;
    s8 message_0a;
    s8 flag_0b;
    ShipCommandEntryMenuTask *task_0c;
    u8 pad_10[6];
    s16 points_16;
    s16 value_18;
    s16 value_1a;
    s16 value_1c;
    s16 value_1e;
} ShipCommandEntryMenuMenu;

typedef struct ShipCommandEntryMenuItems {
    s32 first;
    s32 second;
    s32 third;
} ShipCommandEntryMenuItems;

typedef struct ShipCommandEntryMenuPad {
    u32 held_00;
    u8 pad_04[4];
    u32 pressed_08;
} ShipCommandEntryMenuPad;

typedef struct ShipCommandEntryMenuFlags {
    u8 pad_00[0x84];
    u32 flags_84;
    u8 pad_88[0x74];
    u32 flags_fc;
} ShipCommandEntryMenuFlags;

extern ShipCommandEntryMenuMenu ship_battle_menu;
extern s8 ship_command_window[40];
extern ShipCommandEntryMenuFlags event_flag_bits;
extern ShipCommandEntryMenuPad *pad_record_table[];
extern s32 (*ship_command_page_handlers[8])(ShipCommandEntryMenuMenu *menu);
extern s32 (*ship_command_update_handlers[8])(ShipCommandEntryMenuMenu *menu);
extern s8 ship_menu_flag_saved;
extern s8 lbl_80346F61;
extern s32 ship_menu_published_second;
extern s32 ship_menu_published_first;
extern s32 ship_menu_selection_second;
extern s32 ship_menu_selection_first;
extern s32 *ship_party_menu_caller;
/* Party record table entry (4 bytes), as in ship_party_menu_rows. */
typedef struct PartyRecord {
    s16 kind;
    s16 value;
} PartyRecord;

extern PartyRecord *ship_scene_buffer;
extern s32 ship_turn_counter;
extern s32 field_menu_allowed;
extern s32 player_control_locked;
extern void *window_task_layer;

extern void *ship_weighted_record_slot_base(void);
/* Retail passes the sign-extended command byte; the accepted definition takes a
   pointer, so this caller did not see its prototype. */
extern void ship_status_gauge_set_mode();
extern void ship_status_hud_set_state(s32 value);
extern void ship_status_hud_set_hide(s32 value);
extern void ship_fade_overlay_set_state(u8 value);
extern void ship_command_wheel_reset(void);
extern int ship_command_wheel_is_in_mode(void);
extern void ship_command_wheel_set_mode_second(int sound);
extern void ship_command_wheel_set_hidden(s32 value);
extern void ship_battle_list_set_hidden(s32 value);
extern void ship_name_caption_set_side(int flag);
extern void ship_name_caption_set_text(char *text);
extern void ship_name_caption_set_hidden(s32 mode);
extern s32 ship_rank_panel_in_modes_13_16(void);
extern void ship_rank_panel_set_row_count(s8 count);
extern void ship_rank_panel_recolour_and_publish(void);
extern void ship_rank_panel_cache_words(u32 *arg0);
extern void ship_rank_panel_set_selection_block(const u32 *arg0);
extern void ship_rank_panel_set_selection(s8 selection);
extern s32 ship_rank_panel_flag_set(void);
extern void ship_rank_panel_set_mode(u8 value);
extern void ship_rank_panel_set_byte0(u8 value);
extern void ship_grid_panel_set_selected_choice(s8 kind);
extern void ship_grid_panel_set_byte_03(s8 kind);
extern void ship_grid_panel_set_byte_02(s32 mode);
extern void ship_choice_grid_show_or_hide(s32 value);
extern void ship_menu_panel_store_item_codes(ShipCommandEntryMenuItems *items);
extern void ship_menu_panel_set_stats_record(s32 value);
extern void ship_menu_panel_set_word5(s32 value);
extern void ship_menu_panel_set_word4(s32 value);
extern void ship_menu_panel_set_word3(s32 value);
extern void ship_menu_panel_set_word2(s32 value);
extern void ship_menu_panel_set_byte_04(u8 value);
extern void ship_menu_panel_set_byte_02(u8 value);
extern void ship_menu_panel_set_step(u8 value);
extern void ship_menu_panel_set_hidden(u8 value);
extern void ship_summary_refresh_records(void);
extern s8 *ship_party_record(void);
extern void ship_resource_transfer_task(void);
extern s32 ship_command_row_available(s32 slot, s32 column, s32 kind, s32 value, s32 count);
extern void ship_party_slot_move_to_reserve(s32 index, s32 offset);
extern s32 ship_skill_collect_learned_sorted(u8 *buffer, s8 *entry, s32 index);
extern void ship_command_record_kind0(s32 member, s32 value);
extern void ship_command_availability_mask(s32 row, s32 selection);
extern void ship_command_menu_open_at_first_free(s32 kind);
extern void ship_command_records_decode(void *list, s32 rows, u32 *first, u32 *second);
extern void ship_party_column_open_page(ShipCommandEntryMenuMenu *menu);
extern s32 ship_member4_second_kind_available(void);
extern s32 ship_slots_either_positive(void);
extern int ship_command_list_cursor_step(ShipCommandEntryMenuMenu *menu);
extern void ship_command_column_countdown_step(ShipCommandEntryMenuMenu *menu);
extern void ship_menu_record_reset(void);
extern s32 ship_status_counter_positive(s32 mode, s32 index, s32 button);
extern void ship_display_slots_hide_all(void);
extern void ship_display_slots_rebuild(void);
extern u8 *sound_effect_play(s32 priority, s8 index, s8 variant);
extern ShipCommandEntryMenuTask *task_create_payload_after_current(void *pool, void (*callback)(void), s32 priority);

static inline s32 party_count(void)
{
    s32 count = 0;
    s8 *party = ship_party_record();

    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) {
                break;
            }
        }
    }
    return count;
}

static inline s32 party_size(void)
{
    return party_count();
}

static inline s32 party_rows(void)
{
    s32 count = 0;
    s8 *party = ship_party_record();

    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) {
                break;
            }
        }
    }
    return count * 2;
}

static inline s32 valid_member(s8 *stats, s32 member)
{
    s32 valid = 0;

    if (stats != 0 && member >= 0 && member < 5 && stats[member * 0x22 + 0x74] >= 0) {
        valid = 1;
    }
    return valid;
}

static inline s32 member_level(s32 member)
{
    s32 found;
    s32 level;
    s8 *stats;

    stats = ship_party_record() + 0x238;
    level = 4;
    found = valid_member(stats, member);
    if (found != 0) {
        level = stats[member * 0x22 + 0x74];
    }
    return level;
}

static inline s32 entry_cost(s8 *entry)
{
    s32 cost = 100;

    if (entry != 0) {
        cost = entry[0x1F] + entry[0x20];
    }
    return cost;
}

static inline s32 member_cost(s32 member)
{
    s32 cost = 100;
    s8 *party = ship_party_record();

    if (valid_member(party + 0x238, member)) {
        cost = entry_cost(party + member * 0x22 + 0x298);
    }
    return cost;
}

static inline void clear_slot(s32 index)
{
    if (index >= -4 && index < 4) {
        ship_command_window[0x14 + index * 5] = -1;
        ship_command_window[0x15 + index * 5] = -1;
        ship_command_window[0x16 + index * 5] = -1;
        ship_command_window[0x17 + index * 5] = -1;
        ship_command_window[0x18 + index * 5] = -1;
    }
}

static inline void place_members(s32 count)
{
    s32 i;
    s32 offset;

    for (i = 0, offset = -count; i < count; i++, offset++) {
        ship_party_slot_move_to_reserve(i, offset);
    }
}

static inline s32 first_slot(void)
{
    s32 first;
    s32 count;
    s8 *party;

    first = 0;
    if (ship_turn_counter == 0) {
        first = -4;
    } else {
        count = 0;
        party = ship_party_record();
        if (party != 0) {
            for (count = 0; count < 4; count++) {
                if (party[count] < 0) {
                    break;
                }
            }
        }
        place_members(count);
    }
    return first;
}

static inline void clear_slots(s32 first)
{
    for (; first < 4; first++) {
        clear_slot(first);
    }
}

static inline void clear_free_slots(void)
{
    clear_slots(first_slot());
}

static inline void count_points(ShipCommandEntryMenuMenu *menu)
{
    s8 *party;
    s32 i;
    s32 member;
    s32 total;
    s32 level;
    s32 uses;

    menu->member_02 = 0;
    menu->value_18 = 0;
    menu->value_1a = 0;
    menu->value_1c = 0;
    menu->value_1e = 0;
    party = ship_party_record();
    i = -party_count();
    total = 0;
    for (; i < 0; i++) {
        if (ship_command_window[0x14 + i * 5] == 4) {
            member = ship_command_window[0x16 + i * 5];
            level = member_level(member);
            uses = ship_command_window[0x18 + i * 5];

            switch (level) {
            case 1:
                if (uses >= 0) {
                    total += (uses + 1) * member_cost(member);
                }
                break;
            }
        }
    }
    menu->points_16 = *(s16 *)(party + 8) - total;
    menu->points_16 = menu->points_16 < 0 ? 0 : menu->points_16;
}

static inline void reset_points(ShipCommandEntryMenuMenu *menu)
{
    if (menu != 0) {
        count_points(menu);
    }
}

static inline PartyRecord *current_entry(void)
{
    PartyRecord *entry = 0;

    if (ship_menu_selection_second >= 0) {
        entry = &ship_scene_buffer[ship_menu_selection_second];
    }
    return entry;
}

static inline void end_task(ShipCommandEntryMenuTask *task)
{
    if (task != 0) {
        task->list_24 = 0;
        task->entry_28 = 0;
        task->flags_18 |= 0x40;
    }
}

static inline void release_task(ShipCommandEntryMenuMenu *menu)
{
    if (menu != 0 && menu->task_0c != 0) {
        end_task(menu->task_0c);
        menu->task_0c = 0;
    }
}

static inline void bind_task(ShipCommandEntryMenuTask *task, void *list, void *entry)
{
    if (task != 0) {
        task->list_24 = list;
        task->entry_28 = entry;
    }
}

static inline void attach_task(ShipCommandEntryMenuMenu *menu)
{
    void *list = ship_weighted_record_slot_base();
    PartyRecord *entry = current_entry();

    if (menu != 0 && list != 0 && entry != 0) {
        if (menu->task_0c == 0) {
            menu->task_0c = task_create_payload_after_current(window_task_layer, ship_resource_transfer_task, 8);
            if (menu->task_0c != 0) {
                menu->task_0c->state_19 = 0;
            }
        }
        if (menu->task_0c != 0) {
            bind_task(menu->task_0c, list, entry);
        }
    }
}

static inline s32 list_ready(void)
{
    s32 ready = 0;

    if (!ship_rank_panel_flag_set() && !ship_rank_panel_in_modes_13_16()) {
        ready = 1;
    }
    return ready;
}

static inline void show_rows(u32 *first, u32 *second)
{
    if (first != 0 && second != 0) {
        ship_rank_panel_cache_words(first);
        ship_rank_panel_set_selection_block(second);
    }
}

static inline void open_list(s32 rows)
{
    u32 first[8];
    u32 second[8];
    void *list = ship_weighted_record_slot_base();

    if (list != 0) {
        ship_command_records_decode(list, rows, first, second);
        show_rows(first, second);
    }
    if (ship_turn_counter == 0) {
        ship_rank_panel_recolour_and_publish();
        ship_rank_panel_set_mode(0);
    } else {
        ship_rank_panel_set_mode(10);
    }
}

static inline void open_party_list(void)
{
    open_list(party_size() * 2);
}

static inline void fill_items(ShipCommandEntryMenuItems *items)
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

static inline void refresh_points(ShipCommandEntryMenuMenu *menu)
{
    if (menu != 0) {
        ship_command_availability_mask(menu->member_02, menu->points_16);
    }
}

static inline s32 first_target(s32 column, s32 kind, s32 value)
{
    s32 count;
    s32 slot;
    s32 result;

    count = party_count();
    for (slot = 0; slot >= 0 && slot < count && ship_command_row_available(slot, column, kind, value, count) == 0; slot++) {
    }
    result = slot > -1 ? slot : -1;
    result = result < count ? result : count;
    if (result < 0 || result >= count) {
        result = -1;
    }
    return result;
}

static inline s32 cannon_target(ShipCommandEntryMenuMenu *menu)
{
    return first_target(menu->member_02, 4, 4);
}

static inline s32 target_available(s32 column)
{
    s32 found = 0;
    s32 count;
    s32 slot;
    s32 result;

    count = party_count();
    for (slot = 0; slot >= 0 && slot < count && ship_command_row_available(slot, column, 3, 0, count) == 0; slot++) {
    }
    result = slot > -1 ? slot : -1;
    result = result < count ? result : count;
    if (result < 0 || result >= count) {
        result = -1;
    }
    if (result >= 0) {
        found = 1;
    }
    return found;
}

static inline s32 has_target(ShipCommandEntryMenuMenu *menu)
{
    return target_available(menu->member_02);
}

static inline s32 no_target(ShipCommandEntryMenuMenu *menu)
{
    return !has_target(menu);
}

static inline s32 can_guard(ShipCommandEntryMenuMenu *menu)
{
    s32 member;
    s32 result = 0;
    s32 free;

    if (menu != 0) {
        member = menu->member_02;
        free = 0;
        if (!(event_flag_bits.flags_fc & 0x80000000) && member >= 0 && member < 4) {
            s8 *party = ship_party_record();

            if (party[member] == 0) {
                free = 1;
            }
        }
        if (free) {
            result = 1;
        }
    }
    return result;
}

static inline s32 cannot_guard(ShipCommandEntryMenuMenu *menu)
{
    return !can_guard(menu);
}

static inline s32 has_points(ShipCommandEntryMenuMenu *menu)
{
    s32 result = 0;

    if (menu != 0 && menu->points_16 >= 0) {
        result = 1;
    }
    return result;
}

static inline s32 enough_points(ShipCommandEntryMenuMenu *menu)
{
    s32 points = menu->points_16;
    s32 ok = 0;
    s32 cost = 100;
    s8 *party = ship_party_record();
    s8 *entry;

    if (valid_member(party + 0x238, 4)) {
        cost = 100;
        entry = party + 0x320;
        if (entry != 0) {
            cost = entry[0x1F] + entry[0x20];
        }
    }
    if (points >= cost) {
        ok = 1;
    }
    return ok;
}

static inline s32 short_of_points(ShipCommandEntryMenuMenu *menu)
{
    return !enough_points(menu);
}

static inline s8 *member_entry(s32 member)
{
    s8 *entry = 0;

    if (member >= 0 && member < 4) {
        entry = ship_party_record() + member * 0x1C + 0x1C6;
    }
    return entry;
}

static inline s32 has_item(ShipCommandEntryMenuMenu *menu)
{
    u8 buffer[8];
    s32 found = 0;
    s8 *entry;
    s32 i;

    if (menu != 0) {
        entry = member_entry(menu->member_02);
        if (entry != 0) {
            for (i = 0; i < 6; i++) {
                if (ship_skill_collect_learned_sorted(buffer, entry, i) > 0) {
                    found = 1;
                    break;
                }
            }
        }
    }
    return found;
}

static inline s32 no_item(ShipCommandEntryMenuMenu *menu)
{
    return !has_item(menu);
}

static inline s32 item_count(ShipCommandEntryMenuMenu *menu)
{
    s32 member = menu->member_02;
    s32 count = 0;
    s8 *entry = member_entry(member);

    if (entry != 0) {
        count = entry[0xE];
    }
    return count;
}

static inline void accept_command(ShipCommandEntryMenuMenu *menu)
{
    ship_status_gauge_set_mode(menu->command_03);
    ship_status_hud_set_state(2);
    sound_effect_play(15, 1, 2);
    menu->state_00 = 8;
}

static inline void set_message(ShipCommandEntryMenuMenu *menu, s8 value)
{
    if (menu != 0) {
        menu->message_0a = value;
    }
}

static inline void show_message(ShipCommandEntryMenuMenu *menu, char *text)
{
    ship_name_caption_set_side(0);
    ship_name_caption_set_text(text);
    set_message(menu, 1);
    ship_name_caption_set_hidden(0);
}

static inline s32 message_closed(ShipCommandEntryMenuMenu *menu)
{
    s32 closed = 0;

    if (pad_record_table[0]->pressed_08 & 0xF00) {
        set_message(menu, closed);
        ship_name_caption_set_hidden(1);
        sound_effect_play(15, 1, 7);
        closed = 1;
    }
    return closed;
}

static inline s32 special_kind3(void)
{
    s32 result = 0;

    if (valid_member(ship_party_record() + 0x238, 4)) {
        if (member_level(4) == 3) {
            result = 1;
        }
    }
    return result;
}

static inline s32 multiple_members(void)
{
    s32 result = 0;
    s8 *stats = ship_party_record() + 0x238;

    if (stats != 0 && stats[0x11] >= 2) {
        result = 1;
    }
    return result;
}

static inline void show_cannon_message(ShipCommandEntryMenuMenu *menu)
{
    char *text = "15 Spirit Points are required to fire the\nHarpoon Cannon.";

    ship_name_caption_set_side(0);
    if (special_kind3() && multiple_members()) {
        text = "20 Spirit Points are required to fire the\nMoon Stone Cannon.";
    }
    ship_name_caption_set_text(text);
    set_message(menu, 1);
    ship_name_caption_set_hidden(0);
}

static inline s8 run_command(ShipCommandEntryMenuMenu *menu)
{
    s32 result = 3;

    if (menu->command_03 >= 0 && menu->command_03 < 8 && ship_command_update_handlers[menu->command_03] != 0) {
        result = ship_command_update_handlers[menu->command_03](menu);
    }
    return result;
}

static inline void show_member_status(s32 member)
{
    s8 *party;
    s8 *stats;
    s8 *entry;
    ShipCommandEntryMenuItems items;

    party = ship_party_record();
    stats = party + 0x238;
    entry = party + member * 0x1C + 0x1C6;
    ship_menu_panel_set_byte_02(entry[0xB]);
    ship_menu_panel_set_byte_04(entry[0xC]);
    ship_menu_panel_set_word2(entry[0xE]);
    ship_menu_panel_set_word3(entry[0xD]);
    ship_menu_panel_set_word4(*(s32 *)(stats + 0x18));
    ship_menu_panel_set_word5(*(s32 *)(stats + 0x14));
    ship_menu_panel_set_stats_record((s32)stats);
    fill_items(&items);
    ship_menu_panel_store_item_codes(&items);
    ship_menu_panel_set_step(0x11);
}

static inline void show_status(ShipCommandEntryMenuMenu *menu)
{
    s32 member = menu->member_02;

    show_member_status(member);
}

void ship_command_entry_menu(void)
{
    ShipCommandEntryMenuMenu *menu;
    s32 rows;
    s32 count;

    menu = &ship_battle_menu;
    switch (menu->state_00) {
    case 0:
        if (ship_party_menu_caller != 0) {
            clear_free_slots();
            reset_points(menu);
            menu->command_03 = 3;
            menu->flag_0b = 0;
            ship_fade_overlay_set_state(0x12);
            ship_command_menu_open_at_first_free(menu->member_02);
            if (menu->task_0c != 0 && current_entry() == 0) {
                release_task(menu);
            }
            count = party_size();
            rows = party_rows();
            ship_rank_panel_set_row_count(count);
            ship_rank_panel_set_byte0(0);
            ship_rank_panel_set_selection(-1);
            if (!list_ready()) {
                menu->state_00 = 1;
            } else {
                open_list(rows);
                menu->state_00 = 2;
            }
        }
        break;
    case 1:
        if (list_ready()) {
            open_party_list();
            menu->state_00 = 2;
        }
        break;
    case 2:
        if (ship_rank_panel_flag_set() == 0) {
            if (current_entry() != 0 && menu != 0) {
                attach_task(menu);
            }
            menu->state_00 = 3;
        }
        break;
    case 3:
        ship_party_column_open_page(menu);
        ship_display_slots_rebuild();
        menu->state_00 = 4;
    case 4:
        menu->command_03 = 3;
        menu->flag_0b = 0;
        show_status(menu);
        ship_grid_panel_set_selected_choice(menu->member_02);
        ship_grid_panel_set_byte_03(menu->member_02);
        ship_command_wheel_reset();
        refresh_points(menu);
        if (no_target(menu)) {
            menu->state_00 = 10;
            break;
        }
        ship_command_wheel_set_mode_second(5);
        menu->state_00 = 5;
    case 5:
        if (ship_command_wheel_is_in_mode() == 0) {
            menu->state_00 = 6;
        }
        break;
    case 6: {
        s8 choice = ship_command_list_cursor_step(menu);

        switch (choice) {
        case 0:
            if (cannot_guard(menu)) {
                sound_effect_play(15, 1, 3);
            } else {
                ship_command_record_kind0(menu->member_02, 0);
                sound_effect_play(15, 1, 2);
                menu->state_00 = 16;
            }
            break;
        case 1:
            if (no_target(menu) || ship_slots_either_positive() == 0) {
                sound_effect_play(15, 1, 3);
            } else {
                accept_command(menu);
            }
            break;
        case 2:
            if (no_target(menu) || !has_points(menu)) {
                sound_effect_play(15, 1, 3);
            } else {
                accept_command(menu);
            }
            break;
        case 4:
            if (no_target(menu) || no_item(menu) || item_count(menu) < 1) {
                sound_effect_play(15, 1, 3);
            } else {
                accept_command(menu);
            }
            break;
        case 6:
            if (ship_member4_second_kind_available() == 0) {
                sound_effect_play(15, 1, 3);
            } else if (cannon_target(menu) < 0) {
                sound_effect_play(15, 1, 3);
                menu->state_00 = 12;
            } else if (short_of_points(menu)) {
                sound_effect_play(15, 1, 3);
                menu->state_00 = 14;
            } else {
                accept_command(menu);
            }
            break;
        case 3:
        case 5:
        case 7:
            if (no_target(menu)) {
                sound_effect_play(15, 1, 3);
            } else {
                accept_command(menu);
            }
            break;
        case 8:
            if (menu->member_02 > 0) {
                ship_command_column_countdown_step(menu);
                menu->state_00 = 4;
            }
            break;
        case 9:
            break;
        }
        break;
    }
    case 7:
        if (pad_record_table[0]->pressed_08 & 0x800) {
            lbl_80346F61 = 0;
            if (ship_menu_flag_saved == 0) {
                event_flag_bits.flags_84 &= 0x7FFFFFFF;
            } else {
                event_flag_bits.flags_84 |= 0x80000000;
            }
            player_control_locked = 1;
            field_menu_allowed = 0;
            ship_summary_refresh_records();
            ship_party_column_open_page(menu);
            menu->state_00 = 4;
        }
        break;
    case 8:
        if (menu->command_03 >= 0 && menu->command_03 < 8 && ship_command_page_handlers[menu->command_03] != 0) {
            menu->page_04 = 0;
            menu->page_05 = 0;
            menu->page_06 = 0;
            menu->page_07 = 0;
            menu->page_08 = 0;
            menu->page_09 = 0;
            menu->message_0a = 0;
            menu->flag_0b = 0;
            ship_command_page_handlers[menu->command_03](menu);
        }
        menu->state_00++;
        break;
    case 9: {
        s8 result;
        s32 next;

        result = run_command(menu);
        next = menu->state_00;
        switch (result) {
        case 1:
            next = 6;
            break;
        case 2:
            menu->member_02++;
            if (menu->member_02 < party_size()) {
                next = 4;
            } else {
                next = 16;
            }
            break;
        case 0:
            break;
        }
        menu->state_00 = next;
        if (menu->state_00 != 9) {
            ship_status_hud_set_state(1);
            ship_rank_panel_set_selection(-1);
            ship_grid_panel_set_byte_02(1);
        }
        break;
    }
    case 10:
        show_message(menu, "There are no rounds left to enter commands.\nPlease redo the other character's commands.");
        menu->state_00 = 11;
    case 11:
        if (message_closed(menu)) {
            if (menu->member_02 > 0) {
                ship_command_column_countdown_step(menu);
            }
            menu->state_00 = 4;
        }
        break;
    case 12:
        show_message(menu, "There are no rounds during this turn in which\nthis weapon can be used.");
        menu->state_00 = 13;
    case 13:
        if (message_closed(menu)) {
            menu->state_00 = 6;
        }
        break;
    case 14:
        show_cannon_message(menu);
        menu->state_00 = 15;
    case 15:
        if (message_closed(menu)) {
            menu->state_00 = 6;
        }
        break;
    case 16:
        if (ship_party_menu_caller != 0) {
            *ship_party_menu_caller = 1;
            ship_party_menu_caller = 0;
        }
        ship_status_hud_set_state(1);
        ship_status_hud_set_hide(1);
        ship_command_wheel_set_hidden(1);
        ship_battle_list_set_hidden(1);
        ship_rank_panel_set_byte0(1);
        ship_choice_grid_show_or_hide(1);
        ship_menu_panel_set_hidden(1);
        release_task(menu);
        ship_menu_published_first = ship_menu_selection_first;
        ship_menu_published_second = ship_menu_selection_second;
        ship_menu_selection_first = -1;
        ship_menu_selection_second = -1;
        ship_display_slots_hide_all();
        ship_fade_overlay_set_state(0x16);
        ship_menu_record_reset();
        break;
    }
}

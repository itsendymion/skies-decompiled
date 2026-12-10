typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Command {
    s8 row;
    s8 column;
    s8 slot;
    s8 value;
    s8 row_value;
} Command;

typedef struct Member {
    u8 pad_00[0x14];
    s8 kind_14;
    u8 pad_15[0x0A];
    s8 level_1F;
    s8 bonus_20;
    u8 pad_21;
} Member;

typedef struct Roster {
    u8 pad_00[0x11];
    s8 rank_11;
    u8 pad_12[0x4E];
    Member members_60[5];
} Roster;

typedef struct Party {
    s8 order_000[4];
    u8 pad_004[0x234];
    Roster roster_238;
} Party;

typedef struct Record {
    s16 state_00;
    u8 pad_02[2];
} Record;

typedef struct Menu {
    u8 pad_00;
    s8 state_01;
    s8 column_02;
    u8 pad_03;
    s8 slot_04;
    u8 pad_05[3];
    s8 first_08;
    s8 last_09;
    s8 help_0A;
    u8 pad_0B[0x0B];
    s16 points_16;
    s16 spent_18[4];
} Menu;

typedef struct Input {
    u32 currentButtons;
    u32 previousButtons;
    u32 pressedButtons;
    u32 directionFlags;
    u32 releasedButtons;
    u32 analogX;
    u32 analogY;
    u32 triggerLeft;
    u32 triggerRight;
} Input;

typedef struct Controller {
    u8 pad_00[8];
    u32 flags_08;
} Controller;

extern Controller *pad_record_table[];
extern Input lbl_8030A6D4[];
extern s32 active_pad_index;
extern s8 ship_command_window[];
extern char ship_menu_strings[];

extern Party *ship_party_record(void);
extern Record *ship_weighted_record_slot_base(void);
extern void ship_battle_list_set_kind(s32 value);
extern void ship_battle_list_set_flag_07(s32 value);
extern void ship_battle_list_set_byte_08(s32 value);
extern void ship_battle_list_set_highlighted_row(s8 value);
extern void ship_battle_list_set_sprite_mask(s32 value);
extern void ship_battle_list_set_selected_tab(s32 value);
extern void ship_menu_fill_member_lists(s32 limit);
extern void ship_battle_list_set_header_cursor(s32 value);
extern void ship_battle_list_set_hidden(s32 value);
extern void ship_rank_panel_set_selection(s8 selection);
extern void ship_name_caption_set_hidden(s32 mode);
extern void *sound_effect_play(s32 first, s32 second, s32 third);
extern void ship_party_member_show_name(Menu *menu);
extern void ship_name_caption_set_side(s8 flag);
extern void ship_name_caption_set_text(char *text);
extern void ship_grid_panel_set_byte_02(s32 mode);
extern void ship_status_gauge_set_target(s32 value);
extern s32 ship_command_row_available(s32 slot, s32 column, s32 kind, s32 value, s32 count);
extern s8 ship_party_row_cursor_step(s32 slot, s32 column, s32 kind, s32 value, s32 limit);
extern void ship_command_record_kind4_range(s32 column, s32 first, s32 slot, s32 last);
extern void ship_choice_grid_set_slot_and_row(Command *command);
extern void ship_command_column_replay(s32 column, s32 count);
extern s32 ship_command_row_level_rules(s32 row, s32 column, s32 count);
extern void ship_choice_grid_set_slot(s8 row, s8 column, s8 value);
extern void ship_choice_grid_set_cell_value(s8 row, s8 column, u8 value);
extern void ship_target_cursor_move_variant(Menu *menu);
extern s32 ship_command_cell_flags(s32 row, s32 column);
extern void ship_command_clamp_target_range(s32 slot, s32 first, s32 column, s32 points);
extern s8 ship_command_columns_init_range(s32 slot, s32 first, s32 column, s32 last, s32 points);
extern void ship_target_cursor_move(Menu *menu);
extern s8 ship_command_selection_adjust_endpoint(s32 slot, s32 first, s32 column, s32 last);

static inline s32 party_count(void)
{
    s32 count = 0;
    Party *party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party->order_000[count] < 0) {
                break;
            }
        }
    }
    return count;
}

static inline s32 member_valid(Roster *roster, s32 index)
{
    s32 valid = 0;
    if (roster != 0 && index >= 0 && index < 5 && roster->members_60[index].kind_14 >= 0) {
        valid = 1;
    }
    return valid;
}

static inline s32 member_kind(s32 index)
{
    s32 kind;
    Roster *roster;

    roster = &ship_party_record()->roster_238;
    kind = 4;
    if (member_valid(roster, index)) {
        kind = roster->members_60[index].kind_14;
    }
    return kind;
}

static inline s32 get_value(Member *member)
{
    s32 value = 100;
    if (member) {
        value = member->level_1F + member->bonus_20;
    }
    return value;
}

static inline s32 member_cost(s32 index)
{
    s32 cost = 100;
    Party *party = ship_party_record();
    if (member_valid(&party->roster_238, index)) {
        cost = get_value(&party->roster_238.members_60[index]);
    }
    return cost;
}

static inline s32 rank_ready(void)
{
    s32 ready = 0;
    Roster *roster = &ship_party_record()->roster_238;
    if (roster != 0 && roster->rank_11 >= 2) {
        ready = 1;
    }
    return ready;
}

static inline s32 find_member(s32 first, s32 last, s32 member)
{
    s32 result = -1;
    if (first >= -4 && last < 4) {
        for (result = first; result <= last; result++) {
            if (ship_command_window[0x14 + result * 5] == 4 &&
                member == ship_command_window[0x16 + result * 5]) {
                break;
            }
        }
    }
    return result;
}

static inline s32 already_used(s32 member)
{
    s32 used = 1;
    s32 count = party_count();
    s32 index = -1;
    if (count > 0 && count <= 4) {
        s32 last = count - 1;
        if (last < 4) {
            for (index = 0; index <= last; index++) {
                if (ship_command_window[0x14 + index * 5] == 4 && member == ship_command_window[0x16 + index * 5]) {
                    break;
                }
            }
        }
    }
    if (index >= 0 && index == count) {
        used = 0;
    }
    return used;
}

static inline s32 linked_index(s32 count, s32 member)
{
    s32 index = 0;
    if (count > 0 && count <= 4) {
        index = find_member(-count, -1, member);
    }
    return index;
}

static inline s32 member_selected(s32 index)
{
    s32 selected = 0;
    s32 count = party_count();
    if (index >= 0 && index < count && ship_weighted_record_slot_base()[index].state_00 == 2) {
        selected = 1;
    }
    return selected;
}

static inline s32 menu_kind(Menu *menu)
{
    return member_kind(menu->slot_04);
}

static inline s32 menu_member_valid(Menu *menu)
{
    return member_valid(&ship_party_record()->roster_238, menu->slot_04);
}

static inline s32 slot_valid(s32 slot)
{
    s32 valid = 0;
    s32 count = party_count();
    if (slot >= 0 && slot < count) {
        valid = 1;
    }
    return valid;
}

static inline s32 search_free_slot(Menu *menu)
{
    s32 count;
    s32 slot;
    s32 value;
    s32 member;
    s32 column;
    Party *party;

    member = menu->slot_04;
    count = 0;
    column = menu->column_02;
    party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party->order_000[count] < 0) {
                break;
            }
        }
    }
    for (slot = 0; slot >= 0 && slot < count && ship_command_row_available(slot, column, 4, member, count) == 0; slot++) {
    }
    value = slot > -1 ? slot : -1;
    value = value < count ? value : count;
    if (value < 0 || value >= count) {
        value = -1;
    }
    return value;
}

static inline s32 first_free_slot(Menu *menu)
{
    return search_free_slot(menu);
}

static inline s32 selected_rounds(Menu *menu)
{
    s32 last = menu->last_09;
    s32 first = menu->first_08;
    s32 count = party_count();
    s32 rounds;
    if (last > count - 1) {
        last = count - 1;
    }
    rounds = last - first + 1;
    if (rounds < 0) {
        rounds = 0;
    }
    return rounds;
}

static inline s32 is_clear(s32 flags)
{
    s32 clear = 0;
    if ((flags & 0xC) == 0) {
        clear = 1;
    }
    return clear;
}

static inline s32 is_set(s32 flags)
{
    s32 set = 0;
    if (!is_clear(flags)) {
        set = 1;
    }
    return set;
}

static inline s32 is_marked(s32 flags)
{
    s32 marked = 0;
    if ((flags & 0x12) != 0) {
        marked = 1;
    }
    return marked;
}

static inline s32 is_free(s32 flags)
{
    s32 free = 0;
    if (is_marked(flags) && is_clear(flags)) {
        free = 1;
    }
    return free;
}

static inline s32 is_taken(s32 flags)
{
    s32 taken = 0;
    if (is_marked(flags) && !is_clear(flags)) {
        taken = 1;
    }
    return taken;
}

static inline s32 is_empty(s32 flags)
{
    s32 empty = 0;
    if ((flags & 3) == 0) {
        empty = 1;
    }
    return empty;
}

static inline void set_help(Menu *menu, s32 hidden)
{
    if (menu != 0) {
        menu->help_0A = hidden;
    }
}

static inline void clear_row(s32 row, s32 column)
{
    Command last;
    Command first;

    first.row = row;
    first.column = column;
    first.slot = 1;
    first.row_value = -1;
    first.value = -1;
    ship_choice_grid_set_slot_and_row(&first);
    last.row = row;
    last.column = column;
    last.slot = 3;
    last.row_value = -1;
    last.value = -1;
    ship_choice_grid_set_slot_and_row(&last);
}

static inline void send_command(s8 row, s32 column, s32 slot, s32 value, s32 row_value)
{
    Command command;

    command.row = row;
    command.column = column;
    command.slot = slot;
    command.row_value = row_value;
    command.value = value;
    ship_choice_grid_set_slot_and_row(&command);
}

static inline void mark_start(s8 row, s32 column, s32 value)
{
    send_command(row, column, 1, value, 2);
}

static inline void clear_pair(s32 first, s32 last, s32 column)
{
    clear_row(first, column);
    clear_row(last, column);
}

static inline void reset_menu(Menu *menu)
{
    s32 count = party_count();
    ship_rank_panel_set_selection(-1);
    ship_grid_panel_set_byte_02(1);
    if (menu != 0) {
        ship_status_gauge_set_target(menu->points_16);
        ship_command_column_replay(menu->column_02, count);
    }
}

static inline void clear_rows(Menu *menu)
{
    s32 last = menu->last_09;
    s32 column = menu->column_02;
    s32 i;
    for (i = menu->first_08; i <= last; i++) {
        clear_row(i, column);
    }
}

static inline void release_rows(s32 column, s32 last)
{
    s32 i;
    for (i = 0; i <= last; i++) {
        if (is_empty(ship_command_cell_flags(i, column))) {
            ship_choice_grid_set_slot(i, column, -1);
        }
    }
}

static inline void mark_rows(Menu *menu)
{
    s32 count = party_count();
    s32 column = menu->column_02;
    s32 i;
    s32 flags;
    for (i = menu->first_08; i <= count * 2 - 1; i++) {
        flags = ship_command_cell_flags(i, column);
        if (is_free(flags)) {
            ship_choice_grid_set_slot(i, column, 0x10);
        } else if (is_taken(flags)) {
            ship_choice_grid_set_slot(i, column, 0x11);
        }
    }
}

static inline void mark_row(s32 row, s32 column)
{
    s32 flags = ship_command_row_level_rules(row, column, party_count());
    if (is_clear(flags)) {
        ship_choice_grid_set_slot(row, column, 0x10);
    } else if (is_set(flags)) {
        ship_choice_grid_set_slot(row, column, 0x11);
    }
}

static inline void mark_linked_rows(s32 index, s32 column)
{
    s32 i;
    s32 last = ship_command_window[0x18 + index * 5];
    for (i = 0; i <= last; i++) {
        mark_row(i, column);
    }
}

static inline s32 is_usable(s32 slot)
{
    s32 usable = 0;

    if (member_valid(&ship_party_record()->roster_238, slot)) {
        if (!already_used(slot)) {
            usable = 1;
        }
    }
    return usable;
}

static inline s32 is_affordable(s32 slot, s32 points)
{
    s32 affordable = 0;

    if (points >= member_cost(slot)) {
        affordable = 1;
    }
    return affordable;
}

static inline s32 can_use(Menu *menu)
{
    s32 points = menu->points_16;
    s32 slot = menu->slot_04;
    s32 ok = 0;

    if (is_usable(slot) && is_affordable(slot, points)) {
        ok = 1;
    }
    return ok;
}

static inline s32 close_help(Menu *menu, u32 mask)
{
    s32 closed = 0;
    if (pad_record_table[0]->flags_08 & mask) {
        set_help(menu, 0);
        ship_name_caption_set_hidden(1);
        sound_effect_play(0xF, 1, 7);
        closed = 1;
    }
    return closed;
}

static inline void preview_cost(s32 slot, s32 points)
{
    ship_status_gauge_set_target(points - member_cost(slot));
}

static inline void preview_rounds(s32 points, Menu *menu)
{
    s32 rounds = selected_rounds(menu);
    s32 slot = menu->slot_04;
    ship_status_gauge_set_target(points - rounds * member_cost(slot));
}

static inline void start_selection(Menu *menu, s32 state)
{
    ship_grid_panel_set_byte_02(0);
    preview_cost(menu->slot_04, menu->points_16);
    sound_effect_play(0xF, 1, 2);
    menu->state_01 = state;
}

static inline s32 total_cost(Menu *menu)
{
    s32 cost = member_cost(menu->slot_04);
    if (member_kind(menu->slot_04) == 1) {
        cost *= selected_rounds(menu);
    }
    return cost;
}

static inline s32 input_direction(void)
{
    s32 direction = 0;
    u32 flags = lbl_8030A6D4[active_pad_index].directionFlags;
    if ((flags & 8) != 0) {
        direction = -1;
    }
    if ((flags & 4) != 0) {
        direction++;
    }
    return direction;
}

static inline s32 wrap_slot(s32 slot)
{
    if (slot < 0) {
        slot = 3;
    }
    if (slot > 3) {
        slot = 0;
    }
    return slot;
}

static inline s32 next_member(s32 slot, s32 direction)
{
    s32 index;
    s32 i;
    s32 step;

    index = wrap_slot(slot + direction);
    step = direction > -1 ? direction : -1;
    step = step < 1 ? step : 1;
    if (step != 0) {
        for (i = 0; i < 4; i++) {
            Roster *roster = &ship_party_record()->roster_238;
            if (member_valid(roster, index)) {
                break;
            }
            index = wrap_slot(index + step);
        }
    }
    return index;
}

static inline void move_cursor(Menu *menu)
{
    if (menu != 0) {
        s32 slot = menu->slot_04;
        s32 index = next_member(slot, input_direction());

        ship_battle_list_set_highlighted_row(index);
        if (menu->slot_04 != index) {
            menu->slot_04 = index;
            set_help(menu, 0);
            ship_name_caption_set_hidden(1);
            sound_effect_play(0xF, 1, 0);
        }
    }
}

static inline s32 party_size(void)
{
    return party_count();
}

static inline void mark_unselected(Menu *menu)
{
    s32 count = party_size();
    s32 column = menu->column_02;
    s32 i;

    for (i = 0; i < count; i++) {
        if (!member_selected(i)) {
            mark_row(i, column);
        }
    }
}

static inline s32 round_limit(void)
{
    s32 limit = 0xF;
    if (rank_ready()) {
        limit = 0x19;
    }
    return limit;
}

static inline void mark_linked(Menu *menu)
{
    s32 count;
    s32 slot;
    s32 column;
    s32 index;

    count = party_count();
    slot = menu->slot_04;
    column = menu->column_02;
    if (member_kind(slot) == 1) {
        index = linked_index(count, slot);
        if (index < 0) {
            mark_linked_rows(index, column);
        }
    }
}

s32 ship_command_menu_special_move(Menu *menu)
{
    s32 result;

    result = 0;
    switch (menu->state_01) {
    case 0:
        menu->state_01 = 1;
    case 1: {
        s32 slot = menu->slot_04;
        s32 points = menu->points_16;
        ship_battle_list_set_kind(2);
        ship_battle_list_set_flag_07(1);
        ship_battle_list_set_byte_08(0);
        ship_battle_list_set_highlighted_row(slot);
        ship_battle_list_set_sprite_mask(0);
        ship_battle_list_set_selected_tab(0);
        ship_menu_fill_member_lists(points);
        ship_battle_list_set_header_cursor(0);
        ship_battle_list_set_hidden(0);
        ship_rank_panel_set_selection(-1);
        set_help(menu, 0);
        ship_name_caption_set_hidden(1);
        menu->state_01 = 2;
    }
    case 2:
        move_cursor(menu);
        if (pad_record_table[0]->flags_08 & 0x200) {
            ship_battle_list_set_hidden(1);
            set_help(menu, 0);
            ship_name_caption_set_hidden(1);
            sound_effect_play(0xF, 1, 7);
            result = 1;
        } else if (pad_record_table[0]->flags_08 & 0x100) {
            if (!can_use(menu)) {
                sound_effect_play(0xF, 1, 3);
            } else if (first_free_slot(menu) < 0) {
                ship_name_caption_set_side(menu->slot_04 >= 3);
                ship_name_caption_set_text(ship_menu_strings);
                set_help(menu, 1);
                ship_name_caption_set_hidden(0);
                sound_effect_play(0xF, 1, 3);
                menu->state_01 = 4;
            } else {
                set_help(menu, 0);
                ship_name_caption_set_hidden(1);
                switch (menu_kind(menu)) {
                case 0:
                    start_selection(menu, 5);
                    break;
                case 1:
                    start_selection(menu, 7);
                    break;
                case 2:
                    if (slot_valid(first_free_slot(menu)) == 0) {
                        sound_effect_play(0xF, 1, 3);
                    } else {
                        start_selection(menu, 10);
                    }
                    break;
                case 3:
                    start_selection(menu, 13);
                    break;
                }
            }
        } else if (pad_record_table[0]->flags_08 & 0x400) {
            if (menu_member_valid(menu)) {
                ship_party_member_show_name(menu);
                set_help(menu, 1);
                ship_name_caption_set_hidden(0);
                sound_effect_play(0xF, 1, 6);
                menu->state_01 = 3;
            }
        }
        break;
    case 3:
        if (close_help(menu, 0xF0F)) {
            menu->state_01 = 2;
        }
        break;
    case 4:
        if (close_help(menu, 0xF00)) {
            menu->state_01 = 2;
        }
        break;
    case 5:
        menu->first_08 = first_free_slot(menu);
        menu->state_01 = 6;
    case 6:
        menu->first_08 = ship_party_row_cursor_step(menu->first_08, menu->column_02, 4, menu->slot_04, 0);
        if (pad_record_table[0]->flags_08 & 0x200) {
            clear_row(menu->first_08, menu->column_02);
            reset_menu(menu);
            sound_effect_play(0xF, 1, 7);
            menu->state_01 = 1;
        } else if (pad_record_table[0]->flags_08 & 0x100) {
            ship_command_record_kind4_range(menu->column_02, menu->first_08, menu->slot_04, -1);
            ship_rank_panel_set_selection(-1);
            ship_grid_panel_set_byte_02(1);
            sound_effect_play(0xF, 1, 2);
            menu->state_01 = 15;
        }
        break;
    case 7:
        menu->first_08 = first_free_slot(menu);
        menu->last_09 = menu->first_08;
        mark_linked(menu);
        menu->state_01 = 8;
    case 8:
        ship_target_cursor_move_variant(menu);
        if (pad_record_table[0]->flags_08 & 0x200) {
            clear_rows(menu);
            release_rows(menu->column_02, menu->first_08 - 1);
            reset_menu(menu);
            sound_effect_play(0xF, 1, 7);
            menu->state_01 = 1;
        } else if (pad_record_table[0]->flags_08 & 0x100) {
            s32 value;
            s32 i;
            s32 column = menu->column_02;
            s32 first = menu->first_08;
            s32 last = menu->last_09;

            mark_start(first, column, 1);
            switch (last - first) {
            case 0:
                value = 0x12;
                break;
            case 1:
                value = 0x13;
                break;
            case 2:
                value = 0x14;
                break;
            case 3:
                value = 0x15;
                break;
            default:
                value = 0x12;
                break;
            }
            send_command(first, column, 3, value, 2);
            for (i = first + 1; i <= last; i++) {
                ship_choice_grid_set_cell_value(i, column, 0);
            }
            ship_command_clamp_target_range(menu->slot_04, menu->first_08, menu->column_02, menu->points_16);
            sound_effect_play(0xF, 1, 2);
            menu->state_01 = 9;
        }
        break;
    case 9:
        menu->last_09 = ship_command_columns_init_range(menu->slot_04, menu->first_08, menu->column_02, menu->last_09, menu->points_16);
        preview_rounds(menu->points_16, menu);
        if (pad_record_table[0]->flags_08 & 0x200) {
            clear_rows(menu);
            send_command(menu->first_08, menu->column_02, 1, 1, 0);
            mark_rows(menu);
            ship_command_column_replay(menu->column_02, party_count());
            preview_cost(menu->slot_04, menu->points_16);
            sound_effect_play(0xF, 1, 7);
            menu->state_01 = 8;
        } else if (pad_record_table[0]->flags_08 & 0x100) {
            ship_command_record_kind4_range(menu->column_02, menu->first_08, menu->slot_04, menu->last_09);
            release_rows(menu->column_02, menu->first_08 - 1);
            ship_rank_panel_set_selection(-1);
            ship_grid_panel_set_byte_02(1);
            sound_effect_play(0xF, 1, 2);
            menu->state_01 = 15;
        }
        break;
    case 10:
        menu->first_08 = first_free_slot(menu);
        menu->last_09 = menu->first_08 + 1;
        menu->state_01 = 11;
    case 11:
        ship_target_cursor_move(menu);
        if (pad_record_table[0]->flags_08 & 0x200) {
            s32 first;
            s32 column;
            s32 last;

            column = menu->column_02;
            first = menu->first_08;
            last = menu->last_09;
            clear_pair(first, last, column);
            reset_menu(menu);
            sound_effect_play(0xF, 1, 7);
            menu->state_01 = 1;
        } else if (pad_record_table[0]->flags_08 & 0x100) {
            if (!slot_valid(menu->first_08)) {
                sound_effect_play(0xF, 1, 3);
            } else {
                s32 column = menu->column_02;
                s32 last = menu->last_09;

                mark_start(menu->first_08, column, 0xD);
                send_command(last, column, 3, 0xC, 0);
                ship_command_clamp_target_range(menu->slot_04, menu->first_08, menu->column_02, menu->points_16);
                sound_effect_play(0xF, 1, 2);
                menu->state_01 = 12;
            }
        }
        break;
    case 12:
        menu->last_09 = ship_command_selection_adjust_endpoint(menu->slot_04, menu->first_08, menu->column_02, menu->last_09);
        if (pad_record_table[0]->flags_08 & 0x200) {
            s32 first;
            s32 column;
            s32 last;

            column = menu->column_02;
            first = menu->first_08;
            last = menu->last_09;

            clear_pair(first, last, column);
            send_command(menu->first_08, menu->column_02, 1, 0xD, 0);
            mark_rows(menu);
            ship_command_column_replay(menu->column_02, party_count());
            sound_effect_play(0xF, 1, 7);
            menu->state_01 = 11;
        } else if (pad_record_table[0]->flags_08 & 0x100) {
            ship_command_record_kind4_range(menu->column_02, menu->first_08, menu->slot_04, menu->last_09);
            ship_rank_panel_set_selection(-1);
            ship_grid_panel_set_byte_02(1);
            sound_effect_play(0xF, 1, 2);
            menu->state_01 = 15;
        }
        break;
    case 13: {
        menu->first_08 = first_free_slot(menu);
        mark_unselected(menu);
        menu->state_01 = 14;
    }
    case 14: {
        menu->first_08 = ship_party_row_cursor_step(menu->first_08, menu->column_02, 4, menu->slot_04, round_limit());
        if (pad_record_table[0]->flags_08 & 0x200) {
            clear_row(menu->first_08, menu->column_02);
            release_rows(menu->column_02, party_count() - 1);
            reset_menu(menu);
            sound_effect_play(0xF, 1, 7);
            menu->state_01 = 1;
        } else if (pad_record_table[0]->flags_08 & 0x100) {
            ship_command_record_kind4_range(menu->column_02, menu->first_08, menu->slot_04, -1);
            release_rows(menu->column_02, party_count() - 1);
            ship_rank_panel_set_selection(-1);
            ship_grid_panel_set_byte_02(1);
            sound_effect_play(0xF, 1, 2);
            menu->state_01 = 15;
        }
        break;
    }
    case 15: {
        s32 cost;

        ship_battle_list_set_hidden(1);
        cost = total_cost(menu);
        if (menu != 0 && cost > 0 && cost != 100) {
            menu->points_16 -= cost;
            menu->spent_18[menu->column_02] = cost;
            ship_status_gauge_set_target(menu->points_16);
        }
        set_help(menu, 0);
        ship_name_caption_set_hidden(1);
        result = 2;
        break;
    }
    }
    ship_party_record();
    return result;
}

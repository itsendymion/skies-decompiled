typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

typedef struct Payload {
    u8 unknown_00;
    s8 state, column;
    u8 unknown_03;
    s8 slot;
    u8 unknown_05[3];
    s8 selected, last;
    u8 active;
    u8 unknown_0B[11];
    s16 total;
    s16 costs[4];
} Payload;
typedef struct Command { s8 row, column, slot, value, row_value; } Command;
typedef struct SelectionKind { s16 kind, unknown; } SelectionKind;
typedef struct Input { u32 unknown_00[2], pressed; } Input;

extern Input *pad_record_table[];
extern s8 *ship_party_record(void);
extern SelectionKind *ship_weighted_record_slot_base(void);
extern void ship_grid_panel_set_byte_02(s32);
extern void ship_status_gauge_set_target(s32);
extern s32 ship_command_row_available(s32, s32, s32, s32, s32);
extern s32 ship_command_row_level_rules(s32, s32, s32);
extern s32 ship_command_cell_flags(s32, s32);
extern s32 ship_party_row_cursor_step(s32, s32, s32, s32, s32);
extern void ship_choice_grid_set_slot(s8, s8, s32);
extern void ship_choice_grid_set_slot_and_row(Command *);
extern void ship_rank_panel_set_selection(s8);
extern void ship_command_column_replay(s32, s32);
extern void ship_command_record_kind4_range(s32, s32, s32, s32);
extern void ship_battle_list_set_hidden(s32);
extern void ship_name_caption_set_hidden(s32);
extern void sound_effect_play(s32, s32, s32);

static inline s32 party_count(void)
{
    s32 count = 0;
    s8 *party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) break;
        }
    }
    return count;
}

static inline s32 party_size(void)
{
    return party_count();
}

static inline s32 valid_slot(s8 *slots, s32 slot)
{
    s32 valid = 0;
    if (slots != 0 && slot >= 0 && slot < 5 && slots[slot * 34 + 116] >= 0)
        valid = 1;
    return valid;
}

static inline s32 slot_mode(s32 slot)
{
    s32 found;
    s32 mode;
    s8 *slots;
    slots = ship_party_record() + 0x238;
    mode = 4;
    found = valid_slot(slots, slot);
    if (found != 0) mode = slots[slot * 34 + 116];
    return mode;
}

static inline s32 record_cost(s8 *record)
{
    s32 cost = 100;
    if (record != 0) cost = record[31] + record[32];
    return cost;
}

static inline s32 slot_cost(s32 slot)
{
    s32 cost = 100;
    s8 *state = ship_party_record();
    if (valid_slot(state + 0x238, slot))
        cost = record_cost(state + 0x298 + slot * 34);
    return cost;
}

static inline s32 first_free_slot(Payload *payload)
{
    s32 slot;
    s32 column;
    s32 i;
    s32 count;
    s32 value;

    slot = payload->slot;
    column = payload->column;
    count = party_count();
    for (i = 0; i >= 0 && i < count && ship_command_row_available(i, column, 4, slot, count) == 0; i++) {
    }
    value = i > -1 ? i : -1;
    value = value < count ? value : count;
    if (value < 0 || value >= count) {
        value = -1;
    }
    return value;
}

static inline void set_first_slot(Payload *payload)
{
    payload->selected = first_free_slot(payload);
}

static inline s32 kind_two(s32 index)
{
    s32 result = 0;
    s32 count = party_size();
    if (index >= 0 && index < count && ship_weighted_record_slot_base()[index].kind == 2)
        result = 1;
    return result;
}

static inline s32 flags_clear(s32 flags)
{
    s32 clear = 0;
    if (flags == 0) clear = 1;
    return clear;
}

static inline s32 flags_set(s32 flags)
{
    s32 set = 0;
    if (!flags_clear(flags)) set = 1;
    return set;
}

static inline void mark_member(s32 i, s32 column)
{
    s32 flags = ship_command_row_level_rules(i, column, party_size());
    if (flags_clear(flags & 12)) ship_choice_grid_set_slot(i, column, 16);
    else if (flags_set(flags & 12)) ship_choice_grid_set_slot(i, column, 17);
}
static inline void prepare_column(Payload *payload)
{
    s32 count;
    s32 column;
    s32 i;

    count = party_size();
    column = payload->column;
    for (i = 0; i < count; i++) {
        if (!kind_two(i)) mark_member(i, column);
    }
}

static inline s32 navigation_limit(void)
{
    s32 limit;
    s32 expanded;
    s8 *slots;

    limit = 15;
    expanded = 0;
    slots = ship_party_record() + 0x238;
    if (slots != 0 && slots[17] >= 2) expanded = 1;
    if (expanded) limit = 25;
    return limit;
}

static inline void update_selection(Payload *payload)
{
    payload->selected = ship_party_row_cursor_step(payload->selected, payload->column, 4,
                                   payload->slot, navigation_limit());
}

static inline void clear_markers(Payload *payload)
{
    Command clear_last;
    Command clear_first;
    s32 column;
    s32 selected;

    column = payload->column;
    selected = payload->selected;
    clear_first.row = selected;
    clear_first.column = column;
    clear_first.slot = 1;
    clear_first.row_value = -1;
    clear_first.value = -1;
    ship_choice_grid_set_slot_and_row(&clear_first);
    clear_last.row = selected;
    clear_last.column = column;
    clear_last.slot = 3;
    clear_last.row_value = -1;
    clear_last.value = -1;
    ship_choice_grid_set_slot_and_row(&clear_last);
}

static inline void clear_column(Payload *payload)
{
    s32 last;
    s32 column;
    s32 i;

    last = party_size() - 1;
    column = payload->column;
    for (i = 0; i <= last; i++) {
        s32 flags = ship_command_cell_flags(i, column) & 3;
        if (flags_clear(flags))
            ship_choice_grid_set_slot(i, column, -1);
    }
}

static inline void restore_selection(Payload *payload)
{
    s32 count = party_size();
    ship_rank_panel_set_selection(-1);
    ship_grid_panel_set_byte_02(1);
    if (payload != 0) {
        ship_status_gauge_set_target(payload->total);
        ship_command_column_replay(payload->column, count);
    }
}

static inline void apply_cost(Payload *payload, s32 cost)
{
    if (payload != 0 && cost > 0 && cost != 100) {
        payload->total -= cost;
        payload->costs[payload->column] = cost;
        ship_status_gauge_set_target(payload->total);
    }
}

static inline void finish_selection(Payload *payload)
{
    if (payload != 0) payload->active = 0;
    ship_name_caption_set_hidden(1);
}

static inline void commit_selection(Payload *payload)
{
    s32 cost, last, span, navigation;

    ship_battle_list_set_hidden(1);
    cost = slot_cost(payload->slot);
    if (slot_mode(payload->slot) == 1) {
        last = payload->last;
        span = payload->selected;
        navigation = party_size() - 1;
        if (last > navigation) last = navigation;
        span = last - span + 1;
        if (span < 0) span = 0;
        cost *= span;
    }
    apply_cost(payload, cost);
    finish_selection(payload);
}

static inline void charge_preview(Payload *payload)
{
    s32 previous_total;
    s32 slot;

    payload->slot = 4;
    ship_grid_panel_set_byte_02(0);
    previous_total = payload->total;
    slot = payload->slot;
    ship_status_gauge_set_target(previous_total - slot_cost(slot));
    payload->state = 1;
}

s32 ship_command_menu_special_target(Payload *payload)
{
    s32 result;
    u32 pressed;

    result = 0;
    switch (payload->state) {
    case 0:
        charge_preview(payload);
    case 1:
        set_first_slot(payload);
        prepare_column(payload);
        payload->state = 2;
    case 2:
        update_selection(payload);
        pressed = pad_record_table[0]->pressed;
        if (pressed & 0x200) {
            clear_markers(payload);
            clear_column(payload);
            restore_selection(payload);
            sound_effect_play(15, 1, 7);
            result = 1;
        } else if (pressed & 0x100) {
            ship_command_record_kind4_range(payload->column, payload->selected, payload->slot, -1);
            clear_column(payload);
            ship_rank_panel_set_selection(-1);
            ship_grid_panel_set_byte_02(1);
            sound_effect_play(15, 1, 2);
            payload->state = 3;
        }
        break;
    case 3:
        commit_selection(payload);
        result = 2;
        break;
    }
    return result;
}

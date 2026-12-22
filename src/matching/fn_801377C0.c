typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipCommandMenuOptionMenuState {
    u8 pad_00;
    s8 state;
    s8 player;
    u8 pad_03[3];
    s8 page;
    s8 selection;
    s8 opponent;
    u8 pad_09;
    u8 active;
    u8 pad_0B[5];
    s8 values[6];
    s16 amount;
    s16 costs[4];
} ShipCommandMenuOptionMenuState;

typedef struct ShipCommandMenuOptionInputState {
    u8 pad_00[8];
    u32 buttons;
} ShipCommandMenuOptionInputState;

typedef struct ShipCommandMenuOptionAvailability {
    u8 pad_00[0x58];
    u32 mask;
} ShipCommandMenuOptionAvailability;

typedef struct ShipCommandMenuOptionDefinition {
    u8 pad_00[0x17];
    s8 cost;
    u8 pad_18[0x0C];
} ShipCommandMenuOptionDefinition;

typedef struct ShipCommandMenuOptionSelectionRequest {
    s8 value;
    s8 player;
    s8 mode;
    s8 first;
    s8 second;
} ShipCommandMenuOptionSelectionRequest;

extern ShipCommandMenuOptionInputState *pad_record_table[6];
extern ShipCommandMenuOptionDefinition crew_records[];
extern void *crew_help_texts[];
extern u8 ship_blank_name_text;

extern void ship_status_gauge_set_target(s32 value);
extern void ship_battle_list_set_flag_31(s32 value);
extern void ship_battle_list_set_highlighted_row(s32 value);
extern void ship_battle_list_set_flag_07(s32 value);
extern void ship_battle_list_set_selected_tab(s32 value);
extern void ship_battle_list_set_sprite_mask(s32 value);
extern void ship_battle_list_set_kind(s32 value);
extern void ship_battle_list_set_hidden(s32 value);
extern void ship_name_caption_set_side(s32 value);
extern void ship_name_caption_set_text(const void *value);
extern void ship_name_caption_set_hidden(s32 value);
extern void ship_rank_panel_set_selection(s8 value);
extern void ship_grid_panel_set_byte_02(s32 value);
extern void ship_choice_grid_set_slot_and_row(ShipCommandMenuOptionSelectionRequest *request);
extern u8 *ship_party_record(void);
extern s32 ship_command_row_available(s32 first, s32 second, s32 mode, s32 value, s32 count);
extern s32 ship_option_can_choose(s8 *values, s32 index, s32 amount);
extern void ship_option_record_placement(s32 first, s32 second, s8 *values, s32 index);
extern s32 ship_option_select_and_navigate(s32 first, s32 second, s8 *values, s32 index);
extern void ship_option_menu_navigate(ShipCommandMenuOptionMenuState *data);
extern s32 ship_option_page_collect(s8 *values, s32 page);
extern void ship_option_page_publish(s32 amount, s8 page, s8 *values);
extern void ship_command_column_replay(s32 player, s32 count);
extern void sound_effect_play(s32 first, s32 second, s32 third);


static inline s32 option_at(s8 *values, s32 index)
{
    s32 value;
    s32 valid;

    value = 0x16;
    valid = 0;
    if (index >= 0 && index < 6) {
        valid = 1;
    }
    if (valid != 0) {
        value = values[index];
    }
    return value;
}

static inline s32 option_valid(s32 value)
{
    s32 valid;

    valid = 0;
    if (value >= 0 && value < 0x16) {
        valid = 1;
    }
    return valid;
}

static inline s32 option_owned(s32 value)
{
    ShipCommandMenuOptionAvailability *availability;
    s32 owned;

    owned = 0;
    availability = (ShipCommandMenuOptionAvailability *)(ship_party_record() + 0x238);
    if (availability != 0) {
        if (option_valid(value) != 0) {
            owned = (availability->mask & (1 << value)) != 0;
        }
    }
    return owned;
}

static inline s32 owned_count(void)
{
    s32 count;
    s32 index;

    count = 0;
    index = count;
    do {
        if (option_owned(index) != 0) {
            count++;
        }
        index++;
    } while (index < 0x16);
    return count;
}

static inline s32 page_count(void)
{
    s32 count;
    s32 pages;

    pages = 1;
    count = owned_count();
    if (count != 0) {
        pages = (count + 5) / 6;
    }
    return pages;
}

static inline s32 selection_owned(ShipCommandMenuOptionMenuState *data)
{
    s32 available;
    s32 value;

    available = 0;
    value = option_at(data->values, data->selection);
    if (option_valid(value) != 0) {
        if (option_owned(value) != 0) {
            available = 1;
        }
    }
    return available;
}

static inline s32 definition_cost(ShipCommandMenuOptionDefinition *definition)
{
    s32 cost;

    cost = 0x64;
    if (definition != 0) {
        cost = definition->cost;
    }
    return cost;
}

static inline s32 selection_cost(ShipCommandMenuOptionMenuState *data)
{
    ShipCommandMenuOptionDefinition *definitions;
    s32 cost;
    s32 value;

    definitions = crew_records;
    cost = 0x64;
    value = option_at(data->values, data->selection);
    if (option_valid(value) != 0) {
        cost = definition_cost(&definitions[value]);
    }
    return cost;
}

static inline s32 party_count(void)
{
    s32 count;
    u8 *party;

    count = 0;
    party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if ((s8)party[count] < 0) {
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

static inline void hide_details(ShipCommandMenuOptionMenuState *data)
{
    if (data != 0) {
        data->active = 0;
    }
    ship_name_caption_set_hidden(1);
}

static inline void show_details(ShipCommandMenuOptionMenuState *data)
{
    s32 slot;
    s32 side;
    s32 value;
    void *name;

    name = 0;
    if (data != 0) {
        slot = data->selection;
        side = slot >= 3;
        if (selection_owned(data) != 0) {
            value = option_at(data->values, data->selection);
            if (option_valid(value) != 0) {
                name = crew_help_texts[value];
            }
        }
        if (name == 0) {
            name = &ship_blank_name_text;
        }
        ship_name_caption_set_side((s8)side);
        ship_name_caption_set_text(name);
    }
    if (data != 0) {
        data->active = 1;
    }
    ship_name_caption_set_hidden(0);
}

static inline s32 close_details(ShipCommandMenuOptionMenuState *data)
{
    s32 closed;

    closed = 0;
    if ((pad_record_table[0]->buttons & 0xF0F) != 0) {
        hide_details(data);
        sound_effect_play(0xF, 1, 7);
        closed = 1;
    }
    return closed;
}

static inline s32 first_target(ShipCommandMenuOptionMenuState *data, s32 option)
{
    s32 count;
    s32 player;
    s32 slot;
    s32 value;

    player = data->player;
    count = party_count();
    for (slot = 0; slot >= 0 && slot < count &&
                   ship_command_row_available(slot, player, 7, option, count) == 0;
         slot++) {
    }
    value = slot > -1 ? slot : -1;
    value = value < count ? value : count;
    if (value < 0 || value >= count) {
        value = -1;
    }
    return value;
}

static inline void set_first_target(ShipCommandMenuOptionMenuState *data, s32 option)
{
    data->opponent = first_target(data, option);
}

static inline void show_list(ShipCommandMenuOptionMenuState *data)
{
    s32 selected;
    s32 page;
    s32 amount;

    selected = data->selection;
    page = data->page;
    amount = data->amount;
    ship_battle_list_set_kind(3);
    ship_battle_list_set_flag_07((s8)page_count());
    ship_battle_list_set_flag_31(1);
    ship_battle_list_set_highlighted_row(selected);
    ship_battle_list_set_sprite_mask(0);
    ship_battle_list_set_selected_tab(0);
    ship_option_page_publish(amount, page, data->values);
}

static inline void reset_targets(ShipCommandMenuOptionMenuState *data, s32 count)
{
    ShipCommandMenuOptionSelectionRequest secondary;
    ShipCommandMenuOptionSelectionRequest primary;

    if (data != 0) {
        s32 player;
        s32 opponent;

        player = data->player;
        opponent = data->opponent;
        primary.value = opponent;
        primary.player = player;
        primary.mode = 1;
        primary.second = -1;
        primary.first = -1;
        ship_choice_grid_set_slot_and_row(&primary);
        secondary.value = opponent;
        secondary.player = player;
        secondary.mode = 3;
        secondary.second = -1;
        secondary.first = -1;
        ship_choice_grid_set_slot_and_row(&secondary);
        ship_command_column_replay(data->player, count);
        hide_details(data);
    }
}

static inline void clear_targets(ShipCommandMenuOptionMenuState *data)
{
    s32 count;

    count = party_size();
    reset_targets(data, count);
}

s32 ship_command_menu_option(ShipCommandMenuOptionMenuState *data)
{
    ShipCommandMenuOptionInputState *input;
    s32 option;
    s32 result;
    s32 cost;

    result = 0;

    switch (data->state) {
    case 0:
        data->state = 1;
    case 1:
        ship_option_page_collect(data->values, data->page);
        show_list(data);
        ship_battle_list_set_hidden(0);
        ship_rank_panel_set_selection(-1);
        hide_details(data);
        data->state = 2;

    case 2:
        ship_option_menu_navigate(data);
        input = pad_record_table[0];
        if ((input->buttons & 0x200) != 0) {
            ship_battle_list_set_hidden(1);
            hide_details(data);
            sound_effect_play(0xF, 1, 7);
            result = 1;
        } else if ((input->buttons & 0x100) != 0) {
            if (ship_option_can_choose(data->values, data->selection, data->amount) == 0) {
                sound_effect_play(0xF, 1, 3);
            } else {
                ship_grid_panel_set_byte_02(0);
                ship_status_gauge_set_target(data->amount - selection_cost(data));
                sound_effect_play(0xF, 1, 2);
                data->state = 4;
            }
        } else if ((input->buttons & 0x400) != 0) {
            if (selection_owned(data) != 0) {
                show_details(data);
                sound_effect_play(0xF, 1, 6);
                data->state = 3;
            }
        }
        break;

    case 3:
        if (close_details(data) != 0) {
            data->state = 2;
        }
        break;

    case 4:
        option = option_at(data->values, data->selection);
        set_first_target(data, option);
        data->state = 5;

    case 5:
        data->opponent = ship_option_select_and_navigate(data->opponent, data->player,
                                     data->values, data->selection);
        input = pad_record_table[0];
        if ((input->buttons & 0x200) != 0) {
            ship_status_gauge_set_target(data->amount);
            clear_targets(data);
            ship_rank_panel_set_selection(-1);
            ship_grid_panel_set_byte_02(1);
            sound_effect_play(0xF, 1, 7);
            data->state = 1;
        } else if ((input->buttons & 0x100) != 0) {
            if (ship_option_can_choose(data->values, data->selection, data->amount) == 0) {
                sound_effect_play(0xF, 1, 3);
            } else {
                ship_option_record_placement(data->player, data->opponent, data->values,
                            data->selection);
                ship_rank_panel_set_selection(-1);
                ship_grid_panel_set_byte_02(1);
                sound_effect_play(0xF, 1, 2);
                data->state = 6;
            }
        }
        break;

    case 6:
        ship_battle_list_set_hidden(1);
        cost = selection_cost(data);
        if (data != 0 && cost > 0 && cost != 0x64) {
            data->amount -= cost;
            data->costs[data->player] = cost;
            ship_status_gauge_set_target(data->amount);
        }
        hide_details(data);
        result = 2;
        break;
    }

    return result;
}

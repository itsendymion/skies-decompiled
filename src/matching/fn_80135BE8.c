typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipChoiceGridSetSlotAndRowCommand {
    s8 row;
    s8 column;
    s8 slot;
    s8 value;
    s8 row_value;
} ShipChoiceGridSetSlotAndRowCommand;

extern u8 *ship_party_record(void);
extern void ship_choice_grid_set_slot_and_row(ShipChoiceGridSetSlotAndRowCommand *command);
extern void ship_command_column_replay(int index, int mode);
extern void *sound_effect_play(int first, int second, int third);
extern u8 pad_record_table[];

static inline s32 member_allowance(s32 slot)
{
    s32 found;
    s32 allowance;
    s8 *stats;

    stats = (s8 *)(ship_party_record() + 0x238);
    allowance = -1;
    found = 0;
    if (stats != 0 && slot >= 0 && slot < 5 && stats[slot * 0x22 + 0x74] >= 0) {
        found = 1;
    }
    if (found != 0) {
        allowance = stats[slot * 0x22 + 0x7E];
    }
    return allowance;
}

static inline s32 party_count(void)
{
    s32 count = 0;
    s8 *party = (s8 *)ship_party_record();

    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) {
                break;
            }
        }
    }
    return count;
}

int ship_command_selection_adjust_endpoint(int first, int row, int column, int fallback)
{
    ShipChoiceGridSetSlotAndRowCommand mark_result;
    ShipChoiceGridSetSlotAndRowCommand clear_initial_first;
    ShipChoiceGridSetSlotAndRowCommand clear_initial_last;
    ShipChoiceGridSetSlotAndRowCommand clear_current_first;
    ShipChoiceGridSetSlotAndRowCommand clear_current_last;
    ShipChoiceGridSetSlotAndRowCommand mark_initial;
    int value;
    int flags;
    int mode;
    int count;
    int limit;
    int delta;

    count = party_count();

    clear_initial_first.row = row;
    clear_initial_first.column = column;
    clear_initial_first.slot = 1;
    clear_initial_first.row_value = -1;
    clear_initial_first.value = -1;
    ship_choice_grid_set_slot_and_row(&clear_initial_first);

    clear_initial_last.row = row;
    clear_initial_last.column = column;
    clear_initial_last.slot = 3;
    clear_initial_last.row_value = -1;
    clear_initial_last.value = -1;
    ship_choice_grid_set_slot_and_row(&clear_initial_last);

    clear_current_first.row = fallback;
    clear_current_first.column = column;
    clear_current_first.slot = 1;
    clear_current_first.row_value = -1;
    clear_current_first.value = -1;
    ship_choice_grid_set_slot_and_row(&clear_current_first);

    clear_current_last.row = fallback;
    clear_current_last.column = column;
    clear_current_last.slot = 3;
    clear_current_last.row_value = -1;
    clear_current_last.value = -1;
    ship_choice_grid_set_slot_and_row(&clear_current_last);

    ship_command_column_replay(column, count);

    flags = *(u32 *)(*(u8 **)(pad_record_table + 0) + 8);
    mode = 0;
    if ((flags & 1) != 0) {
        mode = -1;
    }
    if ((flags & 2) != 0) {
        mode++;
    }

    value = member_allowance(first);
    count = party_count();
    limit = count * 2;

    if (row + 1 < 0 || value - 1 < 0 || limit <= 0) {
        first = fallback;
    } else {
        first = limit - 1;
        if (value + row < first) {
            first = value + row;
        }
        delta = fallback + mode;
        delta = delta > 0 ? delta : 0;
        if (delta < first) {
            first = delta;
        }
        if (first < row + 1 || first >= limit) {
            first = fallback;
        }
    }

    if (first != fallback) {
        sound_effect_play(0xF, 1, 0);
    }

    mark_initial.row = row;
    mark_initial.column = column;
    mark_initial.slot = 1;
    mark_initial.row_value = 2;
    mark_initial.value = 0xD;
    ship_choice_grid_set_slot_and_row(&mark_initial);

    mark_result.row = first;
    mark_result.column = column;
    mark_result.slot = 3;
    mark_result.row_value = 0;
    mark_result.value = 0xC;
    ship_choice_grid_set_slot_and_row(&mark_result);

    return first;
}

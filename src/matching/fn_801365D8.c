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
typedef struct ShipPartyRowCursorStepController {
    u8 pad_00[8];
    u32 flags_08;
} ShipPartyRowCursorStepController;

extern ShipPartyRowCursorStepController *pad_record_table[];

static inline s32 party_count(void)
{
    s32 count;
    s8 *party;
    count = 0;
    party = (s8 *)ship_party_record();

    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) {
                break;
            }
        }
    }
    return count;
}

extern int ship_command_row_available(int target, int row, int kind, int member, int count);
extern void ship_rank_panel_set_selection(s8 selection);

static inline int find_target(int current, int column, int kind, int member, int direction)
{
    int candidate;
    int result;
    int count;
    int value;
    count = party_count();
    if (count <= 0) {
        result = current;
    } else {
        value = current + direction;
        value = value > 0 ? value : 0;
        candidate = count - 1;
        if (value < candidate) {
            candidate = value;
        }
        value = direction > -1 ? direction : -1;
        direction = 1;
        if (value < direction) {
            direction = value;
        }
        if (direction != 0) {
            while (candidate >= 0 && candidate < count &&
                   ship_command_row_available(candidate, column, kind, member, count) == 0) {
                candidate += direction;
            }
        }
        value = candidate > -1 ? candidate : -1;
        result = count;
        if (value < result) {
            result = value;
        }
    }
    if (result < 0 || result >= count) {
        result = current;
    }
    return result;
}

static inline int input_direction(void)
{
    int flags;
    int direction;
    flags = pad_record_table[0]->flags_08;
    direction = 0;
    if (flags & 1) {
        direction = -1;
    }
    if (flags & 2) {
        direction++;
    }
    return direction;
}

int ship_party_row_cursor_step(int current, int column, int kind, int member, int marker)
{
    ShipChoiceGridSetSlotAndRowCommand mark_result;
    ShipChoiceGridSetSlotAndRowCommand clear_first;
    ShipChoiceGridSetSlotAndRowCommand clear_last;
    int result;
    int count;

    count = party_count();
    clear_first.row = current;
    clear_first.column = column;
    clear_first.slot = 1;
    clear_first.row_value = -1;
    clear_first.value = -1;
    ship_choice_grid_set_slot_and_row(&clear_first);
    clear_last.row = current;
    clear_last.column = column;
    clear_last.slot = 3;
    clear_last.row_value = -1;
    clear_last.value = -1;
    ship_choice_grid_set_slot_and_row(&clear_last);
    ship_command_column_replay(column, count);
    result = find_target(current, column, kind, member, input_direction());
    if (result != current) {
        sound_effect_play(15, 1, 0);
    }
    ship_rank_panel_set_selection((s8)result);
    mark_result.row = result;
    mark_result.column = column;
    mark_result.slot = 1;
    mark_result.row_value = 0;
    mark_result.value = marker;
    ship_choice_grid_set_slot_and_row(&mark_result);
    return result;
}

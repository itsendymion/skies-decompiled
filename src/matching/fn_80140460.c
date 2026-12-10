typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

extern s8 ship_command_window[];

extern s8 *ship_party_record(void);
extern s32 ship_command_cell_flags(s32 index, s32 mode);
extern void ship_choice_grid_set_slot(s8 row, s8 column, s8 value);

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

static inline s32 party_size(void) { return party_count(); }
static inline s32 party_columns(void) { return party_count() * 2; }

static inline s32 is_listed(s32 flags)
{
    s32 result = 0;

    if (flags & 0x12) {
        result = 1;
    }
    return result;
}

static inline s32 is_open(s32 flags)
{
    s32 result = 0;

    if ((flags & 0xC) == 0) {
        result = 1;
    }
    return result;
}

static inline s32 is_selectable(s32 flags)
{
    s32 result = 0;

    if (is_listed(flags) && is_open(flags)) {
        result = 1;
    }
    return result;
}

static inline s32 is_blocked(s32 flags)
{
    s32 result = 0;

    if (is_listed(flags) && !is_open(flags)) {
        result = 1;
    }
    return result;
}

static inline void mark_slot(s32 row, s32 column)
{
    s32 flags = ship_command_cell_flags(row, column);

    if (is_selectable(flags)) {
        ship_choice_grid_set_slot(row, column, 0x10);
    } else if (is_blocked(flags)) {
        ship_choice_grid_set_slot(row, column, 0x11);
    }
}

static inline void mark_row(s32 row, s32 last)
{
    s32 column;

    for (column = 0; column <= last; column++) {
        mark_slot(row, column);
    }
}

void ship_command_window_mark_target_cells(void)
{
    s32 count;
    s32 last;
    s32 row;
    s32 limit;

    count = party_size();
    limit = party_columns();
    last = party_count() - 1;
    for (row = 0; row < count; row++) {
        if (ship_command_window[row * 5 + 0x14] == -1) {
            continue;
        }
        mark_row(row, last);
    }
    for (; row < limit; row++) {
        mark_row(row, last);
    }
}

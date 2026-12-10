typedef signed char s8;
typedef signed int s32;

extern s8 *ship_party_record(void);
extern s32 ship_item_usable_index(s32 kind, s8 *table, s32 value);
extern void ship_command_record_placement(void *column, void *row, s32 mode, s32 value, s32 extra, s32 last);

static inline void place_selected_item(void *column, void *row, s32 kind, s8 *values, s32 index)
{
    s8 *table;
    s32 result;
    s32 found;
    s8 *state;
    s32 mode;
    s32 value;

    found = 0;
    table = 0;
    result = -1;

    switch (kind) {
    case 0:
        state = ship_party_record();
        if (state != 0) {
            table = state + 0x14E;
        }
        break;
    case 1:
        state = ship_party_record();
        if (state != 0) {
            table = state + 0xE;
        }
        break;
    }
    if (table != 0 && values != 0 && index >= 0 && index < 6) {
        result = ship_item_usable_index(kind, table, values[index]);
    }
    if (result >= 0) {
        found = 1;
    }
    if (found) {
        value = values[index];
        mode = -1;
        switch (kind) {
        case 0:
            mode = 1;
            break;
        case 1:
            mode = 2;
            break;
        }
        if (mode != -1) {
            ship_command_record_placement(column, row, mode, value, -1, -1);
        }
    }
}

void ship_item_record_placement(void *column, void *row, s32 kind, s8 *values, s32 index)
{
    place_selected_item(column, row, kind, values, index);
}

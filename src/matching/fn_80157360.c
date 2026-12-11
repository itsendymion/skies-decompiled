typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipBoardMarkRangeLanesRange {
    u8 pad_00[0x54];
    s8 cells_54[0x4C];
    s32 lo_A0;
    s32 hi_A4;
} ShipBoardMarkRangeLanesRange;

typedef struct ShipBoardMarkRangeLanesBoard {
    u8 pad_00[0x38];
    ShipBoardMarkRangeLanesRange first_38;
    ShipBoardMarkRangeLanesRange second_E0;
} ShipBoardMarkRangeLanesBoard;

typedef struct ShipBoardMarkRangeLanesOwner {
    u8 pad_00[0x10];
    ShipBoardMarkRangeLanesBoard *board_10;
} ShipBoardMarkRangeLanesOwner;

typedef struct ShipBoardMarkRangeLanesEntry {
    u8 pad_00[0x618C];
    s32 x_618C;
    s32 y_6190;
    u8 pad_6194[0x6CCC - 0x6194];
    s32 x2_6CCC;
    s32 y2_6CD0;
    u8 pad_6CD4[0x8454 - 0x6CD4];
    u8 flags_8454[4];
    u8 pad_8458[0x8468 - 0x8458];
} ShipBoardMarkRangeLanesEntry;

typedef struct ShipBoardMarkRangeLanesZone {
    ShipBoardMarkRangeLanesEntry entries_00[4];
    u8 pad_211A0[4];
} ShipBoardMarkRangeLanesZone;

typedef struct ShipBoardMarkRangeLanesCounter {
    s32 count_00;
} ShipBoardMarkRangeLanesCounter;

__declspec(section ".sdata") extern ShipBoardMarkRangeLanesOwner *route_owners[];
extern ShipBoardMarkRangeLanesCounter *ship_selected_route;
extern ShipBoardMarkRangeLanesZone *ship_lane_table;

void ship_board_mark_range_lanes(s32 index)
{
    ShipBoardMarkRangeLanesBoard *board;
    ShipBoardMarkRangeLanesRange *first;
    ShipBoardMarkRangeLanesRange *second;
    ShipBoardMarkRangeLanesEntry *entry;
    s32 col2;
    s32 col;
    s32 row;
    s32 row2;
    s32 k;
    s32 count;
    u8 *flags;

    board = route_owners[index]->board_10;
    first = &board->first_38;
    second = &board->second_E0;
    if (ship_selected_route == 0) {
        return;
    }
    count = ship_selected_route->count_00;
    for (k = 0; k < count; k++) {
        entry = &ship_lane_table[index].entries_00[k];
        flags = entry->flags_8454;
        flags[0] = 0;
        flags[1] = 0;
        flags[2] = 0;
        flags[3] = 0;
        col = (s32)((unsigned int)entry->y_6190 << 7) / 0x10000;
        col2 = (s32)((unsigned int)entry->y2_6CD0 << 7) / 0x10000;
        if (first->cells_54[col] == 0) {
            entry->flags_8454[0] |= 1;
        }
        if (second->cells_54[col] == 0) {
            entry->flags_8454[1] |= 1;
        }
        if (first->cells_54[col2] == 0) {
            entry->flags_8454[2] |= 1;
        }
        if (second->cells_54[col2] == 0) {
            entry->flags_8454[3] |= 1;
        }
        row = entry->x_618C;
        row2 = entry->x2_6CCC;
        if (row < first->lo_A0 || row > first->hi_A4) {
            entry->flags_8454[0] |= 1;
        }
        if (row < second->lo_A0 || row > second->hi_A4) {
            entry->flags_8454[1] = 1;
        }
        if (row2 < first->lo_A0 || row2 > first->hi_A4) {
            entry->flags_8454[2] = 1;
        }
        if (row2 < second->lo_A0 || row2 > second->hi_A4) {
            entry->flags_8454[3] = 1;
        }
    }
}

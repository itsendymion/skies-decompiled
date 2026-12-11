typedef signed int s32;
typedef unsigned int u32;

typedef struct FieldMenuGridCellCountGridEntry {
    s32 field_00[9];
    s32 key_24;
} FieldMenuGridCellCountGridEntry;

typedef struct FieldMenuGridCellCountCursor {
    s32 row_00;
    s32 column_04;
    s32 direction_08;
    s32 wide_0C;
    s32 index_10;
    s32 found_14;
} FieldMenuGridCellCountCursor;

extern FieldMenuGridCellCountGridEntry discovery_entries[];
extern u32 event_flag_bits[];

#define FN80193138_FLAG(n) (event_flag_bits[(u32)(n) >> 5] & (1 << ((u32)(n) & 0x1F)))

/* Number of grid cells: 0x58 (8 columns x 11 rows) for the wide grid, else 0x18 (6 x 4). */
static inline s32 fn_80193138_cell_count(FieldMenuGridCellCountCursor *cursor)
{
    s32 count;

    count = 0x58;
    if (cursor->wide_0C == 0) {
        count = 0x18;
    }
    return count;
}

static inline s32 fn_80193138_grid_index(s32 target)
{
    s32 i;

    for (i = 0; i < 0x58; i++) {
        if (target == discovery_entries[i].key_24) {
            return i;
        }
    }
    if (i == 0x58) {
        return 0;
    }
}

/* Moves the cursor to the next flagged cell (event flag 0xB54 + grid index) in its
 * direction (-1 = backwards), wrapping around the grid; the cell position is
 * recomputed as column + row * columns at each use. */
void field_menu_grid_cell_count(FieldMenuGridCellCountCursor *cursor)
{
    s32 columns;
    s32 count;
    s32 i;
    s32 position;
    s32 row;
    s32 column;

    row = cursor->row_00;
    column = cursor->column_04;
    columns = 8;
    if (cursor->wide_0C == 0) {
        columns = 6;
    }
    count = fn_80193138_cell_count(cursor);
    cursor->found_14 = 0;
    if (cursor->direction_08 == -1) {
        for (i = column + row * columns - 1; i >= 0; i--) {
            if (FN80193138_FLAG(fn_80193138_grid_index(i) + 0xB54)) {
                cursor->found_14 = 1;
                cursor->index_10 = fn_80193138_grid_index(i);
                position = i;
                break;
            }
        }
        if (cursor->found_14 != 1) {
            for (i = count - 1; i > column + row * columns; i--) {
                if (FN80193138_FLAG(fn_80193138_grid_index(i) + 0xB54)) {
                    cursor->found_14 = 1;
                    cursor->index_10 = fn_80193138_grid_index(i);
                    position = i;
                    break;
                }
            }
        }
    } else {
        for (i = column + row * columns + 1; i < count; i++) {
            if (FN80193138_FLAG(fn_80193138_grid_index(i) + 0xB54)) {
                cursor->found_14 = 1;
                cursor->index_10 = fn_80193138_grid_index(i);
                position = i;
                break;
            }
        }
        if (cursor->found_14 != 1) {
            for (i = 0; i < column + row * columns; i++) {
                if (FN80193138_FLAG(fn_80193138_grid_index(i) + 0xB54)) {
                    cursor->found_14 = 1;
                    cursor->index_10 = fn_80193138_grid_index(i);
                    position = i;
                    break;
                }
            }
        }
    }
    if (cursor->found_14 == 1) {
        cursor->row_00 = position / columns;
        cursor->column_04 = position % columns;
    }
}

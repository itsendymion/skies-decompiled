typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleBoardRestoreFootprintPayload {
    u8 pad_00[0x0C];
    s8 column_0C;
    s8 row_0D;
} BattleBoardRestoreFootprintPayload;

typedef struct BattleBoardRestoreFootprintObject {
    u8 pad_00[0x24];
    BattleBoardRestoreFootprintPayload *payload_24;
} BattleBoardRestoreFootprintObject;

typedef struct BattleBoardRestoreFootprintRecord {
    u8 pad_00[0xAC];
    s8 columns_AC;
    s8 rows_AD;
} BattleBoardRestoreFootprintRecord;

extern BattleBoardRestoreFootprintObject *battle_piece_tasks[];
extern BattleBoardRestoreFootprintRecord *battle_members[];
extern u8 *board_grid_empty;
extern u8 *board_grid;

/* Restores slot's footprint on the 11-wide board: copies the columns x rows block at the slot's
 * payload position from the saved grid (board_grid_empty) back into the live grid (board_grid).
 * Both loops are do-while (at least one cell), with signed-byte counters. Returns slot. */
s32 battle_board_restore_footprint(s32 slot)
{
    BattleBoardRestoreFootprintRecord *record;
    s8 x;
    s8 width;
    s8 height;
    s8 i;
    s8 j;
    BattleBoardRestoreFootprintPayload *payload;
    s8 y;

    payload = battle_piece_tasks[slot]->payload_24;
    record = battle_members[slot];
    width = record->columns_AC;
    height = record->rows_AD;
    x = payload->column_0C;
    y = payload->row_0D;
    j = 0;
    do {
        i = 0;
        do {
            board_grid[(x + i) + (y + j) * 11] = board_grid_empty[(x + i) + (y + j) * 11];
            i++;
        } while (i < width);
        j++;
    } while (j < height);
    return slot;
}

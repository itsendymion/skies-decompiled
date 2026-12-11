typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleBoardCopyGridAndMarkPieceData {
    char pad_00[0x0C];
    s8 column;
    s8 row;
} BattleBoardCopyGridAndMarkPieceData;

extern u8 *board_grid_empty;
extern u8 *board_grid;

void battle_board_copy_grid_and_mark_piece(BattleBoardCopyGridAndMarkPieceData *data, s16 index, s16 count, s8 source_column, s8 source_row)
{
    s8 destination_column = data->column;
    s8 destination_row = data->row;
    int column;
    int row;

    for (column = 0; column < count; column++) {
        for (row = 0; row < count; row++) {
            board_grid[(source_row + row) * 0xB + source_column + column] =
                board_grid_empty[(source_row + row) * 0xB + source_column + column];
        }
    }

    for (column = 0; column < count; column++) {
        for (row = 0; row < count; row++) {
            board_grid[(destination_row + row) * 0xB + destination_column + column] =
                index + 0x50;
        }
    }
}

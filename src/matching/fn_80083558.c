typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattlePieceTouchesShape {
    u8 pad_00[0xAC];
    s8 width_AC;
    s8 height_AD;
} BattlePieceTouchesShape;

typedef struct BattlePieceTouchesPiece {
    s16 index_00;
    u8 pad_02[0x06];
    BattlePieceTouchesShape *shape_08;
    s8 x_0C;
    s8 y_0D;
} BattlePieceTouchesPiece;

typedef struct BattlePieceTouchesObject {
    u8 pad_00[0x24];
    BattlePieceTouchesPiece *piece_24;
} BattlePieceTouchesObject;

extern BattlePieceTouchesObject *battle_piece_tasks[];
extern s8 *board_grid;

/* Returns 1 when piece otherIndex's marker (0x50 + otherIndex) occupies a cell of the one-cell ring around piece
 * index on the 11-wide board: the column left of and the column right of the footprint (height + 2 rows starting
 * one row above), then the row above and the row below it (width columns). Coordinates above 11 are skipped, and
 * the scan position only advances after an in-range cell (retail behaviour). */
s32 battle_piece_touches(s32 index, s32 otherIndex)
{
    BattlePieceTouchesPiece *piece;
    u8 key;
    u8 x;
    u8 y;
    u8 width;
    u8 height;
    u8 column;
    u8 row;
    s16 i;

    key = otherIndex + 0x50;
    piece = battle_piece_tasks[index]->piece_24;
    x = (s32)piece->x_0C;
    y = (s32)piece->y_0D;
    width = piece->shape_08->width_AC;
    height = piece->shape_08->height_AD;

    column = x - 1;
    row = y - 1;
    for (i = 0; i < height + 2; i++) {
        if (column <= 11 && row <= 11) {
            if (board_grid[row * 11 + column] == key) {
                return 1;
            }
            row++;
        }
    }
    column = x + width;
    row = y - 1;
    for (i = 0; i < height + 2; i++) {
        if (column <= 11 && row <= 11) {
            if (board_grid[row * 11 + column] == key) {
                return 1;
            }
            row++;
        }
    }
    row = y - 1;
    column = x;
    for (i = 0; i < width; i++) {
        if (column <= 11 && row <= 11) {
            if (board_grid[row * 11 + column] == key) {
                return 1;
            }
            column++;
        }
    }
    row = y + height;
    column = x;
    for (i = 0; i < width; i++) {
        if (column <= 11 && row <= 11) {
            if (board_grid[row * 11 + column] == key) {
                return 1;
            }
            column++;
        }
    }
    return 0;
}

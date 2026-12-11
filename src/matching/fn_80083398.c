typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleBoardFindAdjacentCellShape {
    u8 pad_00[0xAC];
    s8 width_AC;
    s8 height_AD;
} BattleBoardFindAdjacentCellShape;

typedef struct BattleBoardFindAdjacentCellPiece {
    s16 index_00;
    u8 pad_02[0x06];
    BattleBoardFindAdjacentCellShape *shape_08;
    s8 x_0C;
    s8 y_0D;
} BattleBoardFindAdjacentCellPiece;

typedef struct BattleBoardFindAdjacentCellObject {
    u8 pad_00[0x24];
    BattleBoardFindAdjacentCellPiece *piece_24;
} BattleBoardFindAdjacentCellObject;

extern BattleBoardFindAdjacentCellObject *battle_piece_tasks[];

extern s32 battle_board_ship_footprint_fits(BattleBoardFindAdjacentCellPiece *piece, BattleBoardFindAdjacentCellPiece *other, s8 column, s8 row);

s32 battle_board_find_adjacent_cell(s32 index, s32 otherIndex)
{
    s16 i;
    s16 count;
    BattleBoardFindAdjacentCellPiece *piece;
    BattleBoardFindAdjacentCellPiece *other;
    u8 x;
    u8 y;
    u8 otherHeight;
    u8 otherWidth;
    u8 column;
    u8 row;
    u8 width;
    u8 height;

    piece = battle_piece_tasks[index]->piece_24;
    other = battle_piece_tasks[otherIndex]->piece_24;
    width = piece->shape_08->width_AC;
    height = piece->shape_08->height_AD;
    otherWidth = other->shape_08->width_AC;
    otherHeight = other->shape_08->height_AD;
    x = other->x_0C;
    y = other->y_0D;

    count = height + otherHeight + 1;
    row = y - height;
    column = x - width;
    for (i = 0; i < count; i++) {
        if (battle_board_ship_footprint_fits(piece, other, column, row)) {
            return 1;
        }
        row++;
    }
    column = x + otherWidth;
    row = y - height;
    for (i = 0; i < count; i++) {
        if (battle_board_ship_footprint_fits(piece, other, column, row)) {
            return 1;
        }
        row++;
    }

    count = height + otherHeight - 1;
    row = y - height;
    column = x - width + 1;
    for (i = 0; i < count; i++) {
        if (battle_board_ship_footprint_fits(piece, other, column, row)) {
            return 1;
        }
        column++;
    }
    row = y + otherHeight;
    column = x - width + 1;
    for (i = 0; i < count; i++) {
        if (battle_board_ship_footprint_fits(piece, other, column, row)) {
            return 1;
        }
        column++;
    }
    return 0;
}

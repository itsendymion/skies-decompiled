typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

extern void *memcpy(void *dst, const void *src, unsigned long n);
extern s32 __abs(s32 value);

typedef struct BattlePieceCanReachShape {
    u8 pad_00[0xAC];
    s8 width_AC;
    s8 height_AD;
} BattlePieceCanReachShape;

typedef struct BattlePieceCanReachCell {
    s8 x;
    s8 y;
} BattlePieceCanReachCell;

typedef struct BattlePieceCanReachPiece {
    s16 index_00;
    u8 pad_02[0x06];
    BattlePieceCanReachShape *shape_08;
    BattlePieceCanReachCell pos_0C;
    BattlePieceCanReachCell home_0E;
    u8 pad_10[0x04];
    u8 target_14;
    u8 pad_15[0x3E];
    u8 grid_53[121];
} BattlePieceCanReachPiece;

typedef struct BattlePieceCanReachObject {
    u8 pad_00[0x24];
    BattlePieceCanReachPiece *piece_24;
} BattlePieceCanReachObject;

typedef struct BattlePieceCanReachSlot {
    s32 mode_00;
    u8 pad_04[0x0C];
} BattlePieceCanReachSlot;

extern BattlePieceCanReachObject *battle_piece_tasks[];
extern BattlePieceCanReachSlot battle_slots[];
extern BattlePieceCanReachCell battle_board_cells[];
extern s16 battle_board_cell_read;
extern s16 battle_board_cell_count;
extern u8 *board_grid_empty;
extern u8 *board_grid;

extern s32 battle_board_formation_fits(s8 x, s8 y, u8 *grid, s32 index);
/* Retail passes otherIndex in r7 (mr r7, r30 before bl): the callee's unused fifth
   parameter, as in sibling battle_board_record_formation_cell. */
extern void battle_board_spread_from_cell(s8 x, s8 y, u8 *grid, s32 index, s32 other);
extern void battle_board_record_formation_cell(s8 x, s8 y, u8 *grid, s32 first, s32 second);

static inline s32 fn_80082D8C_reachable(BattlePieceCanReachPiece *piece, s8 x, s8 y, u8 *grid, s32 index)
{
    s8 dx;
    s8 dy;

    dx = __abs(piece->pos_0C.x - x);
    dy = __abs(piece->pos_0C.y - y);
    if (dx + dy == 1) {
        return 1;
    }
    if (dx == 1 && dy == 1) {
        if (battle_board_formation_fits(x, piece->pos_0C.y, grid, index) == 0) {
            return 0;
        }
        if (battle_board_formation_fits(piece->pos_0C.x, y, grid, index) == 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

s32 battle_piece_can_reach(s32 index, s32 otherIndex)
{
    BattlePieceCanReachPiece *piece;
    BattlePieceCanReachPiece *other;
    BattlePieceCanReachCell pos;
    BattlePieceCanReachCell otherPos;
    u8 size;
    u8 *grid;
    u8 *p;
    u8 otherWidth;
    u8 otherHeight;
    u8 i;
    u8 j;
    s8 column;
    s8 row;
    BattlePieceCanReachCell *cell;

    battle_board_cell_count = 0;
    battle_board_cell_read = 0;
    piece = battle_piece_tasks[index]->piece_24;
    other = battle_piece_tasks[otherIndex]->piece_24;
    pos = piece->pos_0C;
    otherPos = other->pos_0C;
    memcpy(piece->grid_53, board_grid, 121);
    size = piece->shape_08->width_AC;
    grid = piece->grid_53;
    piece->target_14 = 0;
    if (battle_slots[index].mode_00 == 4 && (column = piece->home_0E.x) != 0) {
        for (; column < piece->home_0E.x + size; column++) {
            p = grid + column;
            for (row = piece->home_0E.y; row < piece->home_0E.y + size; row++) {
                p[row * 11] = 0x7D;
            }
        }
        for (column = piece->pos_0C.x; column < piece->pos_0C.x + size; column++) {
            p = grid + column;
            for (row = piece->pos_0C.y; row < piece->pos_0C.y + size; row++) {
                p[row * 11] = index + 0x50;
            }
        }
    }

    i = size;
    while (i-- != 0) {
        row = pos.y;
        j = size;
        while (j-- != 0) {
            if (i != 0 || j != 0) {
                (grid + (row + j) * 11)[pos.x + i] = (board_grid_empty + (row + j) * 11)[pos.x + i];
            }
        }
    }

    otherWidth = other->shape_08->width_AC;
    otherHeight = other->shape_08->height_AD;
    column = otherPos.x - size;
    for (row = otherPos.y - size; row < otherPos.y + otherHeight + 1; row++) {
        battle_board_record_formation_cell(column, row, grid, index, otherIndex);
    }
    column = otherPos.x + otherWidth;
    for (row = otherPos.y - size; row < otherPos.y + otherHeight + 1; row++) {
        battle_board_record_formation_cell(column, row, grid, index, otherIndex);
    }
    row = otherPos.y - size;
    for (column = otherPos.x - size + 1; column < otherPos.x + otherWidth; column++) {
        battle_board_record_formation_cell(column, row, grid, index, otherIndex);
    }
    row = otherPos.y + otherHeight;
    for (column = otherPos.x - size + 1; column < otherPos.x + otherWidth; column++) {
        battle_board_record_formation_cell(column, row, grid, index, otherIndex);
    }
    for (row = otherPos.y - size + 1; row < otherPos.y; row++) {
        for (column = otherPos.x - size + 1; column < otherPos.x + otherWidth; column++) {
            if ((s8)grid[row * 11 + column] == 0) {
                grid[row * 11 + column] = index + 0x50;
            }
        }
    }
    for (row = otherPos.y; row < otherPos.y + otherHeight; row++) {
        for (column = otherPos.x - size + 1; column < otherPos.x; column++) {
            if ((s8)grid[row * 11 + column] == 0) {
                grid[row * 11 + column] = index + 0x50;
            }
        }
    }

    do {
        cell = &battle_board_cells[battle_board_cell_read];
        battle_board_cell_read++;
        column = cell->x;
        row = cell->y;
        if (battle_board_cell_read >= 0x200) {
            battle_board_cell_read = 0;
        }
        if (fn_80082D8C_reachable(piece, column, row, grid, index)) {
            piece->target_14 = (grid + row * 11)[column];
            return 1;
        }
        battle_board_spread_from_cell(column, row, grid, index, otherIndex);
    } while (battle_board_cell_read != battle_board_cell_count);
    return 0;
}

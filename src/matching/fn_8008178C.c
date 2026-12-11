typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct BattlePieceTryMoveFootprintShip {
    u8 pad_00[0xAC];
    s8 size_AC;
} BattlePieceTryMoveFootprintShip;

typedef struct BattlePieceTryMoveFootprintPiece {
    u8 pad_00[0x0C];
    s8 x_0C;
    s8 y_0D;
    s8 previous_x_0E;
    s8 previous_y_0F;
} BattlePieceTryMoveFootprintPiece;


typedef struct BattlePieceTryMoveFootprintPlacement {
    f32 x_00;
    f32 y_04;
    u8 pad_08[8];
} BattlePieceTryMoveFootprintPlacement;

typedef struct BattlePieceTryMoveFootprintBoard {
    u8 pad_00[0x1C];
    BattlePieceTryMoveFootprintPlacement slots_1C[8];
} BattlePieceTryMoveFootprintBoard;

extern BattlePieceTryMoveFootprintShip *battle_members[];
extern s8 *board_grid;
extern BattlePieceTryMoveFootprintBoard battle_setup;

extern f32 battle_board_cell_position(s8 x, s8 size);
extern f32 battle_board_cell_coordinate(s8 y, s8 size);

s32 battle_piece_try_move_footprint(BattlePieceTryMoveFootprintPiece *piece, s8 x, s8 y, s16 slot)
{
    s32 i;
    s32 j;
    s8 size;
    s8 cell;
    s8 previous_x;
    s8 previous_y;

    size = battle_members[slot]->size_AC;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            cell = board_grid[(x + i) + (y + j) * 11];
            if (cell >= 0x50 && cell < 0x60 && cell != slot + 0x50) {
                return 0;
            }
        }
    }
    previous_x = piece->x_0C;
    previous_y = piece->y_0D;
    piece->previous_x_0E = previous_x;
    piece->previous_y_0F = previous_y;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            board_grid[(x + i) + (y + j) * 11] = slot + 0x50;
        }
    }
    piece->x_0C = x;
    piece->y_0D = y;
    battle_setup.slots_1C[slot].x_00 = battle_board_cell_position(x, size);
    battle_setup.slots_1C[slot].y_04 = battle_board_cell_coordinate(y, size);
    return 1;
}

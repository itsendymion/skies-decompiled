typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattlePieceTracePathShip {
    u8 pad_00[0xAC];
    s8 size_AC;
} BattlePieceTracePathShip;

typedef struct BattlePieceTracePathPiece {
    u8 pad_00[0x0C];
    s8 x_0C;
    s8 y_0D;
    s8 previous_x_0E;
    s8 previous_y_0F;
} BattlePieceTracePathPiece;

extern BattlePieceTracePathShip *battle_members[];

extern void battle_board_copy_grid_and_mark_piece(BattlePieceTracePathPiece *piece, s16 slot, s16 size, s8 x, s8 y);

extern s32 __abs(s32 value);

/* Walk a piece's footprint from its previous square toward its current one,
 * restoring each intermediate square and stamping the current square. */
void battle_piece_trace_path(BattlePieceTracePathPiece *piece, s16 slot)
{
    s8 x;
    s8 y;
    s8 previous_x;
    s8 previous_y;

    x = piece->x_0C;
    y = piece->y_0D;
    previous_x = piece->previous_x_0E;
    previous_y = piece->previous_y_0F;
    if (x != previous_x || y != previous_y) {
        s8 size;
        s8 steps;
        s8 step_y;
        s8 step_x;
        s32 i;
        s8 dx;
        s8 dy;

        dx = previous_x - x;
        dy = previous_y - y;
        size = battle_members[slot]->size_AC;
        if (__abs(dx) > __abs(dy)) {
            steps = __abs(dx);
            step_x = dx / steps;
            step_y = dy / steps;
        } else {
            steps = __abs(dy);
            step_x = dx / steps;
            step_y = dy / steps;
        }
        for (i = 0; i < steps; i++) {
            battle_board_copy_grid_and_mark_piece(piece, slot, size, previous_x - i * step_x, previous_y - i * step_y);
        }
    }
}

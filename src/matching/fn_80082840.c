typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct {
    s8 x;
    s8 y;
} BattleBoardClaimCellCell;

extern BattleBoardClaimCellCell battle_board_cells[];
extern s16 battle_board_cell_count;

extern s32 battle_board_formation_fits(s8 x, s8 y, u8 *grid, s32 first);

/* The grid is plain char here: retail re-masks the cell (clrlwi.) before the
 * zero test, which a u8 view never emits. */
s32 battle_board_claim_cell(s8 x, s8 y, s8 value, char *grid, s32 first)
{
    s32 row;
    u8 cell;

    if (x > 11) {
        return 0;
    }
    if (y > 11) {
        return 0;
    }
    if (battle_board_formation_fits(x, y, (u8 *)grid, first) == 0) {
        return 0;
    }
    row = y * 11;
    cell = grid[row + x];
    if (cell <= value + 1 && cell != 0) {
        return 1;
    }
    battle_board_cells[battle_board_cell_count].x = x;
    battle_board_cells[battle_board_cell_count].y = y;
    grid[row + x] = value + 1;
    battle_board_cell_count++;
    if (battle_board_cell_count >= 0x200) {
        battle_board_cell_count = 0;
    }
    return 2;
}

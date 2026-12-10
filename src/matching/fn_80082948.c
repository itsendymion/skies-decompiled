typedef signed char s8;
typedef unsigned char u8;

extern int battle_board_claim_cell(s8 x, s8 y, u8 value, u8 *grid, int index);

void battle_board_spread_from_cell(s8 x, s8 y, u8 *grid, int index, int other)
{
    u8 value = (grid + y * 11)[x];
    s8 mask = 0;

    if (battle_board_claim_cell(x - 1, y, value, grid, index) == 0) {
        mask = 4;
    }
    if (battle_board_claim_cell(x, y - 1, value, grid, index) == 0) {
        mask += 1;
    }
    if (battle_board_claim_cell(x, y + 1, value, grid, index) == 0) {
        mask += 2;
    }
    if (battle_board_claim_cell(x + 1, y, value, grid, index) == 0) {
        mask += 8;
    }

    if ((mask & 5) == 0) {
        battle_board_claim_cell(x - 1, y - 1, value, grid, index);
    }
    if ((mask & 6) == 0) {
        battle_board_claim_cell(x - 1, y + 1, value, grid, index);
    }
    if ((mask & 9) == 0) {
        battle_board_claim_cell(x + 1, y - 1, value, grid, index);
    }
    if ((mask & 10) == 0) {
        battle_board_claim_cell(x + 1, y + 1, value, grid, index);
    }
}

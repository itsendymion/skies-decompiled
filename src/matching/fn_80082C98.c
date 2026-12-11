typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleBoardRecordFormationCellObject {
    u8 pad_00[0x24];
    void *payload_24;
} BattleBoardRecordFormationCellObject;

typedef struct {
    s8 x;
    s8 y;
} BattleBoardRecordFormationCellCell;

extern BattleBoardRecordFormationCellObject *battle_piece_tasks[];
extern BattleBoardRecordFormationCellCell battle_board_cells[];
extern s16 battle_board_cell_count;

extern s32 battle_board_formation_fits(s8 x, s8 y, u8 *grid, s32 first);
extern s32 battle_board_ship_footprint_fits(void *first, void *second, s8 column, s8 row);

void battle_board_record_formation_cell(s8 x, s8 y, u8 *grid, s32 first, s32 second)
{
    void *context;
    void *other;
    s32 row;

    if (x < 0) {
        return;
    }
    if (x > 10) {
        return;
    }
    if (y < 0) {
        return;
    }
    if (y > 10) {
        return;
    }
    context = battle_piece_tasks[first]->payload_24;
    other = battle_piece_tasks[second]->payload_24;
    if (battle_board_formation_fits(x, y, grid, first) == 0) {
        return;
    }
    if (battle_board_ship_footprint_fits(context, other, x, y) == 0) {
        return;
    }
    battle_board_cells[battle_board_cell_count].x = x;
    battle_board_cells[battle_board_cell_count].y = y;
    row = y * 11;
    grid[row + x] = 1;
    battle_board_cell_count++;
    if (battle_board_cell_count >= 0x200) {
        battle_board_cell_count = 0;
    }
}

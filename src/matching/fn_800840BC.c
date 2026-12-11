typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleBoardBuildCollisionGridState {
    u8 pad_00[0x24];
    u8 *cells_24;
} BattleBoardBuildCollisionGridState;

extern BattleBoardBuildCollisionGridState battle_stage_state;
extern u8 *board_grid;
extern u8 *board_grid_empty;

extern void *arena_allocate_tracked(s32 size);
extern void block_copy_bytes(void *destination, const void *source, u32 size);

void battle_board_build_collision_grid(void)
{
    u8 *cell;
    u8 *grid;
    u8 *source;
    u8 *row;
    s16 y;
    s16 x;

    if (board_grid == 0) {
        board_grid = arena_allocate_tracked(0x79);
    }
    row = board_grid;
    source = battle_stage_state.cells_24;
    for (y = 0; y < 9; y++) {
        cell = source;
        grid = row;
        for (x = 0; x < 9; x++) {
            switch (*cell) {
            case 1:
                grid[0xC] = 0x7D;
                break;
            case 2:
            case 4:
                grid[0xC] = 0x7C;
                break;
            default:
                grid[0xC] = 0;
                break;
            }
            cell++;
            grid++;
        }
        source += 9;
        row += 11;
    }
    grid = board_grid;
    for (x = 0; x < 11; x++) {
        *grid++ = 0x7F;
    }
    for (y = 0; y < 9; y++) {
        grid[0] = 0x7F;
        grid[10] = 0x7F;
        grid += 11;
    }
    for (x = 0; x < 11; x++) {
        *grid++ = 0x7F;
    }
    if (board_grid_empty == 0) {
        board_grid_empty = arena_allocate_tracked(0x79);
    }
    block_copy_bytes(board_grid_empty, board_grid, 0x79);
}

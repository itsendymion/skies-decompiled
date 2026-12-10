typedef signed char s8;
typedef unsigned char u8;

extern u8 *board_grid;
extern void battle_board_pick_neighbour_by_direction(s8 *position, int remaining, u8 *grid, s8 *delta);

int battle_piece_path_walk_and_mark(s8 *state)
{
    s8 position[2];
    s8 delta[2];
    s8 old_x;
    s8 old_y;
    s8 *path;
    int remaining;
    int count;
    u8 *grid;
    s8 marker;
    s8 grid_y;
    s8 grid_x;
    int offset;

    if (state[0x16] == 1 || state[0x16] == 2) {
        state[0x14] = 0;
        return 0;
    }

    count = ((u8 *)state)[0x14];
    position[0] = state[0x0C];
    path = state;
    remaining = count;
    grid = (u8 *)(state + 0x53);
    position[1] = state[0x0D];
    delta[0] = 0;
    delta[1] = 0;

    while ((s8)remaining > 0) {
        old_x = position[0];
        old_y = position[1];
        battle_board_pick_neighbour_by_direction(position, remaining, grid, delta);
        marker = remaining + 0x60;
        remaining--;
        delta[0] = old_x - position[0];
        delta[1] = old_y - position[1];
        path[0x17] = position[0];
        path[0x18] = position[1];
        path += 2;
        grid_y = position[1];
        grid_x = position[0];
        (board_grid + (s8)grid_y * 11)[(s8)grid_x] = marker;
    }

    offset = (s8)count * 2;
    state[0x17 + offset] = -1;
    return count;
}

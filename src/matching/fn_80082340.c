typedef signed char s8;
typedef unsigned char u8;

extern u8 *battle_piece_tasks[];

int battle_piece_moves_twice(int index)
{
    s8 *state = *(s8 **)(battle_piece_tasks[index] + 0x24);
    s8 initial_x = state[0x17];
    s8 delta_x;
    s8 delta_y;
    int count = 0;

    if (initial_x == -1) {
        return 0;
    }
    if (state[0x19] == -1) {
        return 0;
    }

    delta_x = initial_x - state[0x0C];
    delta_y = state[0x18] - state[0x0D];

    do {
        if (delta_x != 0 || delta_y != 0) {
            count++;
        }
        state += 2;
    } while (state[0x19] != -1);

    return count >= 2;
}

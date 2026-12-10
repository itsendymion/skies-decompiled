typedef signed char s8;
typedef unsigned char u8;

int battle_board_pick_neighbour_by_direction(s8 *position, s8 value, u8 *grid, u8 *direction)
{
    s8 x = position[0];
    s8 mode = ((s8)direction[0] + 1) * 16 + direction[1] + 1;
    s8 y = position[1];
    s8 *row;

    switch (mode) {
    case 0x00:
        if ((s8)(grid + y * 11)[x - 12] == value) {
            position[1] = y - 1;
            position[0] = x - 1;
            return 1;
        }
        break;
    case 0x01:
        if ((s8)(grid + y * 11)[x - 1] == value) {
            position[0] = x - 1;
            return 1;
        }
        break;
    case 0x02:
        if ((s8)(grid + y * 11)[x + 10] == value) {
            position[1] = y + 1;
            position[0] = x - 1;
            return 1;
        }
        break;
    case 0x10:
        if ((s8)(grid + y * 11)[x - 11] == value) {
            position[1] = y - 1;
            return 1;
        }
        break;
    case 0x12:
        if ((s8)(grid + y * 11)[x + 11] == value) {
            position[1] = y + 1;
            return 1;
        }
        break;
    case 0x20:
        if ((s8)(grid + y * 11)[x - 10] == value) {
            position[1] = y - 1;
            position[0] = x + 1;
            return 1;
        }
        break;
    case 0x21:
        if ((s8)(grid + y * 11)[x + 1] == value) {
            position[0] = x + 1;
            return 1;
        }
        break;
    case 0x22:
        if ((s8)(grid + y * 11)[x + 12] == value) {
            position[1] = y + 1;
            position[0] = x + 1;
            return 1;
        }
        break;
    }
    row = (s8 *)(grid + y * 11);
    if (row[x - 1] == value) {
        position[0] = x - 1;
    } else if (row[x + 1] == value) {
        position[0] = x + 1;
    } else if (row[x - 11] == value) {
        position[1] = y - 1;
    } else if (row[x + 11] == value) {
        position[1] = y + 1;
    } else if (row[x - 12] == value) {
        position[1] = y - 1;
        position[0] = x - 1;
    } else if (row[x + 10] == value) {
        position[1] = y + 1;
        position[0] = x - 1;
    } else if (row[x - 10] == value) {
        position[1] = y - 1;
        position[0] = x + 1;
    } else if (row[x + 12] == value) {
        position[1] = y + 1;
        position[0] = x + 1;
    } else {
        return 0;
    }
    return 1;
}

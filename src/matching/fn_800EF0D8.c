typedef unsigned char u8;
typedef signed int s32;

typedef struct WorldmapGridEdgesBuildMap {
    u8 pad_00[0x74];
    u8 edges_74[12][14][4];
} WorldmapGridEdgesBuildMap;

extern u8 worldmap_screen_cells_open[12][14];
extern WorldmapGridEdgesBuildMap *worldmap_screen_state;

/* Pass 2: turn one cell's four accumulated neighbour flag bytes into edge kinds. */
static inline void decode_cell_edges(s32 row, s32 col)
{
    u8 fourth;
    u8 third;
    u8 second;
    u8 first;

    switch (worldmap_screen_state->edges_74[row][col][0]) {
    case 1:
        first = 3;
        break;
    case 0x10:
        first = 4;
        break;
    case 0x11:
        if (worldmap_screen_state->edges_74[row][col][1] == 1 && worldmap_screen_state->edges_74[row][col][2] == 0x10) {
            first = 2;
        } else if (worldmap_screen_state->edges_74[row][col][1] == 1) {
            if (worldmap_screen_state->edges_74[row][col][2] == 0x12) {
                first = 2;
            } else {
                first = 3;
            }
        } else if (worldmap_screen_state->edges_74[row][col][2] == 0x10) {
            if (worldmap_screen_state->edges_74[row][col][1] == 0x21) {
                first = 2;
            } else {
                first = 4;
            }
        } else {
            first = 5;
        }
        break;
    case 0xFF:
        first = 0;
        break;
    default:
        first = 1;
        break;
    }

    switch (worldmap_screen_state->edges_74[row][col][1]) {
    case 1:
        second = 8;
        break;
    case 0x20:
        second = 9;
        break;
    case 0x21:
        if (worldmap_screen_state->edges_74[row][col][0] == 1 && worldmap_screen_state->edges_74[row][col][3] == 0x20) {
            second = 7;
        } else if (worldmap_screen_state->edges_74[row][col][0] == 1) {
            if (worldmap_screen_state->edges_74[row][col][3] == 0x22) {
                second = 7;
            } else {
                second = 8;
            }
        } else if (worldmap_screen_state->edges_74[row][col][3] == 0x20) {
            if (worldmap_screen_state->edges_74[row][col][0] == 0x11) {
                second = 7;
            } else {
                second = 9;
            }
        } else {
            second = 10;
        }
        break;
    case 0xFF:
        second = 0;
        break;
    default:
        second = 6;
        break;
    }

    switch (worldmap_screen_state->edges_74[row][col][2]) {
    case 2:
        third = 13;
        break;
    case 0x10:
        third = 14;
        break;
    case 0x12:
        if (worldmap_screen_state->edges_74[row][col][0] == 0x10 && worldmap_screen_state->edges_74[row][col][3] == 2) {
            third = 12;
        } else if (worldmap_screen_state->edges_74[row][col][3] == 2) {
            if (worldmap_screen_state->edges_74[row][col][0] == 0x11) {
                third = 12;
            } else {
                third = 13;
            }
        } else if (worldmap_screen_state->edges_74[row][col][0] == 0x10) {
            if (worldmap_screen_state->edges_74[row][col][3] == 0x22) {
                third = 12;
            } else {
                third = 14;
            }
        } else {
            third = 15;
        }
        break;
    case 0xFF:
        third = 0;
        break;
    default:
        third = 11;
        break;
    }

    switch (worldmap_screen_state->edges_74[row][col][3]) {
    case 2:
        fourth = 18;
        break;
    case 0x20:
        fourth = 19;
        break;
    case 0x22:
        if (worldmap_screen_state->edges_74[row][col][2] == 2 && worldmap_screen_state->edges_74[row][col][1] == 0x20) {
            fourth = 17;
        } else if (worldmap_screen_state->edges_74[row][col][2] == 2) {
            if (worldmap_screen_state->edges_74[row][col][1] == 0x21) {
                fourth = 17;
            } else {
                fourth = 18;
            }
        } else if (worldmap_screen_state->edges_74[row][col][1] == 0x20) {
            if (worldmap_screen_state->edges_74[row][col][2] == 0x12) {
                fourth = 17;
            } else {
                fourth = 19;
            }
        } else {
            fourth = 20;
        }
        break;
    case 0xFF:
        fourth = 0;
        break;
    default:
        fourth = 16;
        break;
    }

    if (worldmap_screen_state->edges_74[row][col][0] == 0x11 && worldmap_screen_state->edges_74[row][col][1] == 0x21 &&
        worldmap_screen_state->edges_74[row][col][2] == 0x12 && worldmap_screen_state->edges_74[row][col][3] == 0x22) {
        first = 2;
        second = 7;
        third = 12;
        fourth = 17;
    }
    worldmap_screen_state->edges_74[row][col][0] = first;
    worldmap_screen_state->edges_74[row][col][1] = second;
    worldmap_screen_state->edges_74[row][col][2] = third;
    worldmap_screen_state->edges_74[row][col][3] = fourth;
}

void worldmap_grid_edges_build(void)
{
    s32 row;
    s32 col;

    for (row = 0; row < 12; row++) {
        for (col = 0; col < 14; col++) {
            if (worldmap_screen_cells_open[row][col] != 0) {
                worldmap_screen_state->edges_74[row][col][0] = 0xFF;
                worldmap_screen_state->edges_74[row][col][1] = 0xFF;
                worldmap_screen_state->edges_74[row][col][2] = 0xFF;
                worldmap_screen_state->edges_74[row][col][3] = 0xFF;
                if (col > 0) {
                    worldmap_screen_state->edges_74[row][col - 1][1] |= 0x20;
                    worldmap_screen_state->edges_74[row][col - 1][3] |= 0x20;
                    if (worldmap_screen_cells_open[row][col - 1] == 0) {
                        if (row > 0) {
                            if (worldmap_screen_cells_open[row - 1][col] != 0) {
                                worldmap_screen_state->edges_74[row - 1][col - 1][3] |= 0x20;
                            } else {
                                worldmap_screen_state->edges_74[row - 1][col - 1][3] |= 0x22;
                            }
                        }
                        if (row < 11) {
                            if (worldmap_screen_cells_open[row + 1][col] != 0) {
                                worldmap_screen_state->edges_74[row + 1][col - 1][1] |= 0x20;
                            } else {
                                worldmap_screen_state->edges_74[row + 1][col - 1][1] |= 0x21;
                            }
                        }
                    }
                }
                if (col < 13) {
                    worldmap_screen_state->edges_74[row][col + 1][0] |= 0x10;
                    worldmap_screen_state->edges_74[row][col + 1][2] |= 0x10;
                    if (worldmap_screen_cells_open[row][col + 1] == 0) {
                        if (row > 0) {
                            if (worldmap_screen_cells_open[row - 1][col] != 0) {
                                worldmap_screen_state->edges_74[row - 1][col + 1][2] |= 0x10;
                            } else {
                                worldmap_screen_state->edges_74[row - 1][col + 1][2] |= 0x12;
                            }
                        }
                        if (row < 11) {
                            if (worldmap_screen_cells_open[row + 1][col] != 0) {
                                worldmap_screen_state->edges_74[row + 1][col + 1][0] |= 0x10;
                            } else {
                                worldmap_screen_state->edges_74[row + 1][col + 1][0] |= 0x11;
                            }
                        }
                    }
                }
                if (row > 0) {
                    worldmap_screen_state->edges_74[row - 1][col][2] |= 2;
                    worldmap_screen_state->edges_74[row - 1][col][3] |= 2;
                }
                if (row < 11) {
                    worldmap_screen_state->edges_74[row + 1][col][0] |= 1;
                    worldmap_screen_state->edges_74[row + 1][col][1] |= 1;
                }
            }
        }
    }

    for (row = 0; row < 12; row++) {
        for (col = 0; col < 14; col++) {
            decode_cell_edges(row, col);
        }
    }
}

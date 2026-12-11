typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattlePieceStepAwayFromTargetEntry {
    s8 index;
    u8 pad_01[3];
    s32 value;
    s32 cost_08;
} BattlePieceStepAwayFromTargetEntry;

typedef struct BattlePieceStepAwayFromTargetTarget {
    u8 pad_00[0x0C];
    u8 x_0C;
    u8 y_0D;
} BattlePieceStepAwayFromTargetTarget;

typedef struct BattlePieceStepAwayFromTargetObject {
    u8 pad_00[0x24];
    BattlePieceStepAwayFromTargetTarget *target_24;
} BattlePieceStepAwayFromTargetObject;

typedef struct BattlePieceStepAwayFromTargetData {
    s16 index_00;
    u8 pad_02[0x0A];
    u8 x_0C;
    u8 y_0D;
    u8 pad_0E[9];
    s8 next_x_17;
    s8 next_y_18;
} BattlePieceStepAwayFromTargetData;

typedef union BattlePieceStepAwayFromTargetPosition {
    u16 pair;
    s8 bytes[2];
} BattlePieceStepAwayFromTargetPosition;

extern BattlePieceStepAwayFromTargetObject *battle_piece_tasks[];
extern BattlePieceStepAwayFromTargetEntry board_step_candidates[12];
extern s8 *board_grid;

extern s32 battle_board_formation_fits(s8 x, s8 y, s8 *grid, s32 index);
extern void battle_board_collect_candidates(s32 index, BattlePieceStepAwayFromTargetEntry *entries, s32 mode);

extern s32 __abs(s32 value);

void battle_piece_step_away_from_target(BattlePieceStepAwayFromTargetData *data, s32 mode)
{
    BattlePieceStepAwayFromTargetPosition position;
    s16 index;
    s32 current;
    s32 i; /* entry counter, reused for the stepped x coordinate */
    s32 target;
    s8 y;
    s32 previous;
    BattlePieceStepAwayFromTargetTarget *goal;
    s8 sx;
    s8 sy;
    s8 dx;
    s8 dy;
    s8 x;
    s8 ny;
    s8 *grid;
    s32 step_y;

    index = data->index_00;
    for (i = 0; i < 12; i++) {
        board_step_candidates[i].value = 127;
        board_step_candidates[i].index = -1;
    }
    battle_board_collect_candidates(index, board_step_candidates, mode);
    position.pair = *(u16 *)&data->x_0C;
    previous = board_step_candidates[0].cost_08;
    target = board_step_candidates[0].index;
    if (target == -1) {
        data->next_x_17 = 0;
        data->next_y_18 = 0;
    } else {
        ny = y = position.bytes[1];
        x = position.bytes[0];
        sy = y;
        sx = x;
        grid = board_grid;
        goal = battle_piece_tasks[target]->target_24;
        dx = sx - goal->x_0C;
        dy = sy - goal->y_0D;
        if (dx == 0) {
            if (dy > 0) {
                if (battle_board_formation_fits(x, (s8)(sy + 1), grid, index) != 0) {
                    ny++;
                } else if ((s8)x > 5) {
                    if (battle_board_formation_fits((s8)(sx - 1), ny, grid, index) != 0) {
                        x--;
                    } else if (battle_board_formation_fits((s8)(sx + 1), ny, grid, index) != 0) {
                        x++;
                    }
                } else {
                    if (battle_board_formation_fits((s8)(sx + 1), ny, grid, index) != 0) {
                        x++;
                    } else if (battle_board_formation_fits((s8)(sx - 1), ny, grid, index) != 0) {
                        x--;
                    }
                }
            } else {
                if (battle_board_formation_fits(x, (s8)(sy - 1), grid, index) != 0) {
                    ny--;
                } else if ((s8)x > 5) {
                    if (battle_board_formation_fits((s8)(sx - 1), ny, grid, index) != 0) {
                        x--;
                    } else if (battle_board_formation_fits((s8)(sx + 1), ny, board_grid, index) != 0) {
                        x++;
                    }
                } else {
                    if (battle_board_formation_fits((s8)(sx + 1), ny, board_grid, index) != 0) {
                        x++;
                    } else if (battle_board_formation_fits((s8)(sx - 1), ny, board_grid, index) != 0) {
                        x--;
                    }
                }
            }
        }
        if (dx > 0) {
            if (dy == 0) {
                i = (s8)x + 1;
                if (battle_board_formation_fits((s8)i, ny, board_grid, index) != 0) {
                    x++;
                } else {
                    step_y = (s8)ny;
                    if (step_y > 5) {
                        if (battle_board_formation_fits((s8)i, (s8)(step_y - 1), board_grid, index) != 0) {
                            x++;
                            ny--;
                        } else if (battle_board_formation_fits((s8)i, (s8)(step_y + 1), grid, index) != 0) {
                            x++;
                            ny++;
                        }
                    } else {
                        if (battle_board_formation_fits((s8)i, (s8)(step_y + 1), grid, index) != 0) {
                            x++;
                            ny++;
                        } else if (battle_board_formation_fits((s8)i, (s8)(step_y - 1), grid, index) != 0) {
                            x++;
                            ny--;
                        }
                    }
                }
            }
            if (dy > 0) {
                i = (s8)x + 1;
                step_y = (s8)ny + 1;
                if (battle_board_formation_fits((s8)i, (s8)step_y, grid, index) != 0) {
                    x++;
                    ny++;
                } else if (dx > dy) {
                    if (battle_board_formation_fits((s8)i, ny, grid, index) != 0) {
                        x++;
                    } else if (battle_board_formation_fits(x, (s8)step_y, grid, index) != 0) {
                        ny++;
                    }
                } else {
                    if (battle_board_formation_fits(x, (s8)step_y, grid, index) != 0) {
                        ny++;
                    } else if (battle_board_formation_fits((s8)i, ny, grid, index) != 0) {
                        x++;
                    }
                }
            }
            if (dy < 0) {
                i = (s8)x + 1;
                step_y = (s8)ny - 1;
                if (battle_board_formation_fits((s8)i, (s8)step_y, grid, index) != 0) {
                    x++;
                    ny--;
                } else if (dx > __abs(dy)) {
                    if (battle_board_formation_fits((s8)i, ny, grid, index) != 0) {
                        x++;
                    } else if (battle_board_formation_fits(x, (s8)step_y, grid, index) != 0) {
                        ny--;
                    }
                } else {
                    if (battle_board_formation_fits(x, (s8)step_y, grid, index) != 0) {
                        ny--;
                    } else if (battle_board_formation_fits((s8)i, ny, grid, index) != 0) {
                        x++;
                    }
                }
            }
        }
        if (dx < 0) {
            if (dy == 0) {
                i = (s8)x - 1;
                if (battle_board_formation_fits((s8)i, ny, grid, index) != 0) {
                    x--;
                } else {
                    step_y = (s8)ny;
                    if (step_y > 5) {
                        if (battle_board_formation_fits((s8)i, (s8)(step_y - 1), grid, index) != 0) {
                            x--;
                            ny--;
                        } else if (battle_board_formation_fits((s8)i, (s8)(step_y + 1), grid, index) != 0) {
                            x--;
                            ny++;
                        }
                    } else {
                        if (battle_board_formation_fits((s8)i, (s8)(step_y + 1), grid, index) != 0) {
                            x--;
                            ny++;
                        } else if (battle_board_formation_fits((s8)i, (s8)(step_y - 1), grid, index) != 0) {
                            x--;
                            ny--;
                        }
                    }
                }
            }
            if (dy > 0) {
                i = (s8)x - 1;
                step_y = (s8)ny + 1;
                if (battle_board_formation_fits((s8)i, (s8)step_y, grid, index) != 0) {
                    x--;
                    ny++;
                } else if (__abs(dx) > dy) {
                    if (battle_board_formation_fits((s8)i, ny, grid, index) != 0) {
                        x--;
                    } else if (battle_board_formation_fits(x, (s8)step_y, grid, index) != 0) {
                        ny++;
                    }
                } else {
                    if (battle_board_formation_fits(x, (s8)step_y, grid, index) != 0) {
                        ny++;
                    } else if (battle_board_formation_fits((s8)i, ny, grid, index) != 0) {
                        x--;
                    }
                }
            }
            if (dy < 0) {
                i = (s8)x - 1;
                step_y = (s8)ny - 1;
                if (battle_board_formation_fits((s8)i, (s8)step_y, grid, index) != 0) {
                    x--;
                    ny--;
                } else if (__abs(dx) > __abs(dy)) {
                    if (battle_board_formation_fits((s8)i, ny, grid, index) != 0) {
                        x--;
                    } else if (battle_board_formation_fits(x, (s8)step_y, grid, index) != 0) {
                        ny--;
                    }
                } else {
                    if (battle_board_formation_fits(x, (s8)step_y, grid, index) != 0) {
                        ny--;
                    } else if (battle_board_formation_fits((s8)i, ny, grid, index) != 0) {
                        x--;
                    }
                }
            }
        }
        data->x_0C = x;
        data->y_0D = ny;
        for (i = 0; i < 12; i++) {
            board_step_candidates[i].value = 127;
            board_step_candidates[i].index = -1;
        }
        battle_board_collect_candidates(index, board_step_candidates, mode);
        current = board_step_candidates[0].cost_08;
        data->x_0C = position.bytes[0];
        data->y_0D = y;
        if (previous < current) {
            data->next_x_17 = x;
            data->next_y_18 = ny;
        } else {
            data->next_x_17 = 0;
            data->next_y_18 = 0;
        }
    }
}

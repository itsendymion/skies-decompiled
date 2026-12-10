typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn80134754Cell {
    s16 value_00;
    u8 flag_02;
    u8 pad_03;
} Fn80134754Cell;

typedef struct Fn80134754Source {
    u8 pad_00[0x0E];
    Fn80134754Cell grid_0E[10][8];
    Fn80134754Cell extra_14E[5][6];
} Fn80134754Source;

typedef struct Fn80134754State {
    u8 pad_00[0x3EC];
    Fn80134754Cell grid_3EC[10][8];
    u8 pad_52C[0x66C - 0x52C];
    Fn80134754Cell extra_66C[5][6];
} Fn80134754State;

typedef struct Fn80134754Game {
    u8 pad_00[0x328];
    Fn80134754State state_328;
} Fn80134754Game;

extern Fn80134754Game game_progress;

void ship_summary_restore_lists(Fn80134754Source *source)
{
    Fn80134754State *state;
    s32 i;
    s32 j;

    if (source == 0) {
        return;
    }
    state = &game_progress.state_328;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 8; j++) {
            state->grid_3EC[i][j].value_00 = source->grid_0E[i][j].value_00;
            state->grid_3EC[i][j].flag_02 = source->grid_0E[i][j].flag_02;
        }
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 6; j++) {
            state->extra_66C[i][j].value_00 = source->extra_14E[i][j].value_00;
            state->extra_66C[i][j].flag_02 = source->extra_14E[i][j].flag_02;
        }
    }
}

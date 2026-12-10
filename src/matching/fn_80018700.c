typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn80018700State {
    u8 pad_00[0x14];
    s8 slots[9][9];
} Fn80018700State;

extern Fn80018700State battle_state;

void battle_grid9_clear_value(s8 value) {
    s16 row;
    s16 column;

    for (row = 0; row < 9; row++) {
        for (column = 0; column < 9; column++) {
            if (battle_state.slots[row][column] == value) {
                battle_state.slots[row][column] = -1;
            }
        }
    }
}

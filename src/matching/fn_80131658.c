typedef signed char s8;
typedef unsigned char u8;

extern void *ship_choice_grid;

typedef struct Fn80131658Command {
    s8 row;
    s8 column;
    s8 slot;
    u8 value;
    u8 row_value;
} Fn80131658Command;

typedef struct Fn80131658Table {
    u8 pad_00[9];
    u8 slot_values[8][4][4];
    u8 row_values[1][4];
} Fn80131658Table;

void ship_choice_grid_set_slot_and_row(Fn80131658Command *command) {
    s8 row = command->row;
    s8 column = command->column;
    s8 slot = command->slot;
    Fn80131658Table *table =
        *(Fn80131658Table **)((u8 *)ship_choice_grid + 0x24);

    table->slot_values[row][column][slot] = command->value;
    table = *(Fn80131658Table **)((u8 *)ship_choice_grid + 0x24);
    table->row_values[row][column] = command->row_value;
}

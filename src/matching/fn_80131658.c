typedef signed char s8;
typedef unsigned char u8;

extern void *ship_choice_grid;

typedef struct ShipChoiceGridSetSlotAndRowCommand {
    s8 row;
    s8 column;
    s8 slot;
    u8 value;
    u8 row_value;
} ShipChoiceGridSetSlotAndRowCommand;

typedef struct ShipChoiceGridSetSlotAndRowTable {
    u8 pad_00[9];
    u8 slot_values[8][4][4];
    u8 row_values[1][4];
} ShipChoiceGridSetSlotAndRowTable;

void ship_choice_grid_set_slot_and_row(ShipChoiceGridSetSlotAndRowCommand *command) {
    s8 row = command->row;
    s8 column = command->column;
    s8 slot = command->slot;
    ShipChoiceGridSetSlotAndRowTable *table =
        *(ShipChoiceGridSetSlotAndRowTable **)((u8 *)ship_choice_grid + 0x24);

    table->slot_values[row][column][slot] = command->value;
    table = *(ShipChoiceGridSetSlotAndRowTable **)((u8 *)ship_choice_grid + 0x24);
    table->row_values[row][column] = command->row_value;
}

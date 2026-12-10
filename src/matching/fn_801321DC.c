/* Reset grid slots, command defaults, and the selected resource pair. */
typedef signed char s8;
typedef unsigned char u8;
typedef struct {
    char unknown_00[0x24];
    s8 *data;
    void **resources;
} State;
extern State *ship_choice_grid;
extern void *ship_hud_sprites2, *ship_hud_sprites3;
extern u8 party_derived_stats[];
extern const float lbl_8034A5AC;
extern void *sprite_file_find_group(void *, int);
typedef struct {
    s8 first, second, third, value;
} Defaults;
static inline void set_command(Defaults *command) {
    ship_choice_grid->data[0xa9] = command->first;
    ship_choice_grid->data[0xaa] = command->second;
    ship_choice_grid->data[0xab] = command->third;
    ship_choice_grid->data[0xac] = command->value;
}
typedef struct {
    s8 row, column, slot;
    s8 value, row_value;
} SlotCommand;
typedef struct {
    s8 pad[9];
    s8 slots[8][4][4];
    s8 rows[8][4];
} Table;
static inline void set_slot(SlotCommand *command) {
    s8 row = command->row, column = command->column, slot = command->slot;
    Table *table = (Table *)ship_choice_grid->data;
    table->slots[row][column][slot] = command->value;
    table = (Table *)ship_choice_grid->data;
    table->rows[row][column] = command->row_value;
}

void ship_grid_panel_reset_slots(void) {
    s8 row, column, slot;
    Defaults defaults;
    Defaults *command = &defaults;
    SlotCommand slot_command;
    for (row = 0; row < 8; row++)
        for (column = 0; column < 4; column++)
            for (slot = 0; slot < 4; slot++) {
                slot_command.row = row;
                slot_command.column = column;
                slot_command.slot = slot;
                slot_command.value = -1;
                slot_command.row_value = -1;
                set_slot(&slot_command);
            }
    ship_choice_grid->data[2] = 0;
    ship_choice_grid->data[3] = 0;
    *(float *)(ship_choice_grid->data + 4) = lbl_8034A5AC;
    ship_choice_grid->data[8] = -1;
    ship_choice_grid->data[0x29] = 0;
    ship_choice_grid->data[0x91] = 0;
    ship_choice_grid->data[0xd] = 4;
    ship_choice_grid->data[0x8a] = 1;
    ship_choice_grid->data[0x21] = 10;
    ship_choice_grid->data[0x8f] = 2;
    command->first = command->second = command->third = 0;
    command->value = -1;
    set_command(command);
    ship_choice_grid->data[0xad] = 0;
    if ((ship_choice_grid->data[0xae] = party_derived_stats[0x2d4]) == 3) {
        ship_choice_grid->resources[0] = sprite_file_find_group(ship_hud_sprites2, 0x52);
        ship_choice_grid->resources[1] = sprite_file_find_group(ship_hud_sprites2, 0x53);
    } else {
        ship_choice_grid->resources[0] = sprite_file_find_group(ship_hud_sprites3, 0x52);
        ship_choice_grid->resources[1] = sprite_file_find_group(ship_hud_sprites3, 0x53);
    }
}

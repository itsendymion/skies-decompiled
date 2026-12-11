typedef struct ShipGridPanelCreateTaskState {
    unsigned char pad[0x24];
    unsigned char *field_24;
} ShipGridPanelCreateTaskState;

extern void *task_layer4;
extern ShipGridPanelCreateTaskState *ship_choice_grid;

ShipGridPanelCreateTaskState *task_set_task(void *arg0, void (*arg1)(void *));
void *arena_allocate_tracked(int size);
void ship_grid_panel_task(void *arg0);

/* Create the grid-panel task (callback ship_grid_panel_task) with a 0xB0-byte
   payload, initially hidden (byte 0 = 1). */
void ship_grid_panel_create_task(void) {
    ship_choice_grid = task_set_task(task_layer4, ship_grid_panel_task);
    ship_choice_grid->field_24 = arena_allocate_tracked(0xB0);

    if (ship_choice_grid != 0) {
        ship_choice_grid->field_24[0] = 1;
    }
}

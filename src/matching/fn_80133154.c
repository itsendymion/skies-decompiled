typedef struct ShipMenuPanelCreateTaskState {
    unsigned char pad[0x24];
    unsigned char *field_24;
} ShipMenuPanelCreateTaskState;

extern void *task_layer4;
extern ShipMenuPanelCreateTaskState *ship_menu_panel;

ShipMenuPanelCreateTaskState *task_set_task(void *arg0, void (*arg1)(void *));
void *arena_allocate_tracked(int size);
void ship_results_panel_task(void *arg0);

/* Create the menu-panel task (callback ship_results_panel_task) with a 0x28-byte
   payload, initially hidden (byte 0 = 1). */
void ship_menu_panel_create_task(void) {
    ship_menu_panel = task_set_task(task_layer4, ship_results_panel_task);
    ship_menu_panel->field_24 = arena_allocate_tracked(0x28);

    if (ship_menu_panel != 0) {
        ship_menu_panel->field_24[0] = 1;
    }
}

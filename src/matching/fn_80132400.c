typedef struct ShipThirdPanelCreateTaskState {
    unsigned char pad[0x24];
    unsigned char *field_24;
} ShipThirdPanelCreateTaskState;

extern void *task_layer4;
extern ShipThirdPanelCreateTaskState *ship_third_panel;

ShipThirdPanelCreateTaskState *task_set_task(void *arg0, void (*arg1)(void *));
void *arena_allocate_tracked(int size);
void ship_third_panel_task(void *arg0);

/* Create the third panel task (callback ship_third_panel_task) with a 0x7C-byte
   payload, initially hidden (byte 0 = 1). */
void ship_third_panel_create_task(void) {
    ship_third_panel = task_set_task(task_layer4, ship_third_panel_task);
    ship_third_panel->field_24 = arena_allocate_tracked(0x7C);

    if (ship_third_panel != 0) {
        ship_third_panel->field_24[0] = 1;
    }
}

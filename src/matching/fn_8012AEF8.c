typedef struct ShipStatusGaugeCreateTaskState {
    unsigned char pad[0x24];
    unsigned char *field_24;
} ShipStatusGaugeCreateTaskState;

extern void *task_layer4;
extern ShipStatusGaugeCreateTaskState *ship_status_gauge;

ShipStatusGaugeCreateTaskState *task_set_task(void *arg0, void (*arg1)(void *));
void *arena_allocate_tracked(int size);
void ship_status_gauge_init_payload(void);
void ship_status_gauge_task(void *arg0);

/* Creates the ship_status_gauge gauge task (callback ship_status_gauge_task) under parent
 * task_layer4, allocates and initialises its 0x48-byte payload, and
 * starts it hidden. */
void ship_status_gauge_create_task(void) {
    ship_status_gauge = task_set_task(task_layer4, ship_status_gauge_task);
    /* Task pointer is not null-checked before this store (retail). */
    ship_status_gauge->field_24 = arena_allocate_tracked(0x48);
    ship_status_gauge_init_payload();

    if (ship_status_gauge != 0) {
        /* Payload byte 0: hidden flag (draw runs only while 0). */
        ship_status_gauge->field_24[0] = 1;
    }
}

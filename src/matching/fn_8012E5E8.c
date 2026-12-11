typedef struct ShipBattleListCreateTaskState {
    unsigned char pad[0x24];
    unsigned char *field_24;
} ShipBattleListCreateTaskState;

extern void *task_layer4;
extern ShipBattleListCreateTaskState *ship_battle_list;

ShipBattleListCreateTaskState *task_set_task(void *arg0, void (*arg1)(void *));
void *arena_allocate_tracked(int size);
void ship_battle_list_task(void *arg0);

/* Creates the battle list task (callback ship_battle_list_task) with its 0x38-byte
 * payload and starts it hidden. */
void ship_battle_list_create_task(void) {
    ship_battle_list = task_set_task(task_layer4, ship_battle_list_task);
    ship_battle_list->field_24 = arena_allocate_tracked(0x38);

    if (ship_battle_list != 0) {
        /* Hidden; ship_battle_list_reset_payload installs the other defaults. */
        ship_battle_list->field_24[0] = 1;
    }
}

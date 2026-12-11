typedef struct BattleWheelMenuCreateTaskState {
    unsigned char pad[0x24];
    void* field_24;
} BattleWheelMenuCreateTaskState;

extern void* task_layer4;
extern BattleWheelMenuCreateTaskState* battle_wheel_menu_task_ptr;

BattleWheelMenuCreateTaskState* task_set_task(void* arg0, void (*arg1)(void*));
void* arena_allocate_tracked(int size);
void battle_wheel_menu_task(void* arg0);

/* Creates the seven-option wheel menu task (battle_wheel_menu_task) under task_layer4
   with a one-pointer payload at +0x24 holding arg0 (the menu). */
void battle_wheel_menu_create_task(void* arg0) {
    battle_wheel_menu_task_ptr = task_set_task(task_layer4, battle_wheel_menu_task);
    battle_wheel_menu_task_ptr->field_24 = arena_allocate_tracked(4);
    *(void**)battle_wheel_menu_task_ptr->field_24 = arg0;
}

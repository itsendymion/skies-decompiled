typedef struct BattleMenuIconCreateTaskState {
    unsigned char pad[0x24];
    void* field_24;
} BattleMenuIconCreateTaskState;

extern void* task_layer4;
extern BattleMenuIconCreateTaskState* battle_menu_icon_task_ptr;

BattleMenuIconCreateTaskState* task_set_task(void* arg0, void (*arg1)(void*));
void* arena_allocate_tracked(int size);
void battle_menu_icon_task(void* arg0);

/* Creates the menu icon task (battle_menu_icon_task) under task_layer4 with a
   one-pointer payload at +0x24 holding arg0 (the menu data). */
void battle_menu_icon_create_task(void* arg0) {
    battle_menu_icon_task_ptr = task_set_task(task_layer4, battle_menu_icon_task);
    battle_menu_icon_task_ptr->field_24 = arena_allocate_tracked(4);
    *(void**)battle_menu_icon_task_ptr->field_24 = arg0;
}

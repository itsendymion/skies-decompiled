typedef struct BattleStatusTextCreateTaskState {
    unsigned char pad[0x24];
    void* field_24;
} BattleStatusTextCreateTaskState;

extern void* task_layer4;
extern BattleStatusTextCreateTaskState* battle_status_text_task_ptr;

BattleStatusTextCreateTaskState* task_set_task(void* arg0, void (*arg1)(void*));
void* arena_allocate_tracked(int size);
void battle_status_panel_task(void* arg0);

/* Creates the party status text task (battle_status_panel_task) under task_layer4 with
   a one-pointer payload at +0x24 holding arg0 (the status panel). */
void battle_status_text_create_task(void* arg0) {
    battle_status_text_task_ptr = task_set_task(task_layer4, battle_status_panel_task);
    battle_status_text_task_ptr->field_24 = arena_allocate_tracked(4);
    *(void**)battle_status_text_task_ptr->field_24 = arg0;
}

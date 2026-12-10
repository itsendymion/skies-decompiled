extern void *task_layer4;
extern void *party_gauge_hud_task;
extern void *portrait_model_file;

void battle_gauge_hud_task(void);
void *task_set_task(void *arg0, void (*arg1)(void));
void battle_portrait_create_task(void *arg0);

/*
 * Creates the party HP/MP gauge HUD task (battle_gauge_hud_task) and the party
 * portrait model task.
 */
void battle_gauge_create_tasks(void) {
    party_gauge_hud_task = task_set_task(task_layer4, battle_gauge_hud_task);
    battle_portrait_create_task(portrait_model_file);
}

extern void* task_layer4;
extern void* battle_helper_task;

void* task_set_task(void* arg0, void (*arg1)(void));
void battle_music_mood_task(void);
void battle_helper_task_small(void);

/* Spawns a child task of pool task_layer4 into battle_helper_task:
   battle_music_mood_task for arg0 == 1, battle_helper_task_small for arg0 == 0, nothing
   otherwise. Caller: battle_setup_members_and_formation. */
void battle_helper_task_spawn(int arg0) {
    if (arg0 == 1) {
        battle_helper_task = task_set_task(task_layer4, battle_music_mood_task);
    } else if (arg0 == 0) {
        battle_helper_task = task_set_task(task_layer4, battle_helper_task_small);
    }
}

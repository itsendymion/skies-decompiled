typedef signed short s16;

extern void* battle_kind_task_callbacks[22];

void* battle_task_kind_callback(s16 index) {
    return battle_kind_task_callbacks[index];
}

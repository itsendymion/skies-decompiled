typedef signed short s16;

extern void* effect_task_callbacks[5];

void* window_effect_task_by_index(s16 index) {
    return effect_task_callbacks[index];
}

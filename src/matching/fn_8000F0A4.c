typedef signed short s16;

extern void* battle_stage_kind_callbacks[14];

void* battle_stage_task_kind_callback(s16 index) {
    return battle_stage_kind_callbacks[index];
}

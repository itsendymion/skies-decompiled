typedef signed int s32;
typedef unsigned char u8;

typedef struct TaskQueueByPriorityTask {
    void *callback_00;
    struct TaskQueueByPriorityTask *next_04;
    u8 pad_08[0x18];
    float value_20;
} TaskQueueByPriorityTask;

extern TaskQueueByPriorityTask *task_deferred_queue[];
extern s32 task_deferred_count;

/*
 * Inserts a task into the deferred queue task_deferred_queue in ascending order of
 * priority +0x20 (after equal ones). No capacity or flushed-state (-1) check.
 */
void task_queue_by_priority(TaskQueueByPriorityTask *task) {
    s32 index = 0;

    while (index < task_deferred_count && task->value_20 >= task_deferred_queue[index]->value_20) {
        index++;
    }

    {
        s32 i;

        for (i = task_deferred_count; i > index; i--) {
            task_deferred_queue[i] = task_deferred_queue[i - 1];
        }
    }

    task_deferred_queue[index] = task;
    task_deferred_count++;
}

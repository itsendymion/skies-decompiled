typedef signed int s32;
typedef unsigned char u8;

typedef struct TaskCreateRootsTask {
    void* callback_00;
    struct TaskCreateRootsTask* next_04;
    u8 pad_08[0x0C];
    s32 index_14;
    u8 flags_18;
    u8 pad_19[0x02];
    u8 flags_1b;
    u8 pad_1c[0x04];
    float value_20;
} TaskCreateRootsTask;

extern char task_scheduler_root[];
extern float lbl_8034C5B8;

extern void* arena_allocate_counted_flagged_list0(s32 count, s32 size);

/*
 * Creates one root task per entry of a null-terminated callback table,
 * linked after the sentinel in table order, with index 0, 1, 2, ...,
 * priority 0.0f and no parent. Stops quietly if an allocation fails.
 */
void task_create_roots(void** callbacks) {
    TaskCreateRootsTask* cursor = (TaskCreateRootsTask*)(task_scheduler_root + 8);
    void* callback;
    s32 index = 0;
    u8 zero = 0;
    float value = lbl_8034C5B8;

    while ((callback = *callbacks++) != 0) {
        TaskCreateRootsTask* task = arena_allocate_counted_flagged_list0(1, 0x40);

        if (task == 0) {
            return;
        }

        task->value_20 = value;
        task->next_04 = cursor->next_04;
        cursor->next_04 = task;
        cursor = task;
        task->callback_00 = callback;
        task->index_14 = index++;
        task->flags_18 = zero;
        task->flags_1b = zero;
    }
}

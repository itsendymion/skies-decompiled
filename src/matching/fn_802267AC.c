typedef signed int s32;
typedef unsigned char u8;

typedef struct TaskCreateAfterParentTask {
    void *callback_00;
    struct TaskCreateAfterParentTask *next_04;
    struct TaskCreateAfterParentTask *parent_08;
    void *field_0c;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 pad_19[0x02];
    u8 child_count_1b;
    u8 pad_1c[0x04];
    float value_20;
} TaskCreateAfterParentTask;

extern char task_scheduler_root[];
extern float lbl_8034C5B8;

extern TaskCreateAfterParentTask *arena_allocate_counted_flagged_list0(s32 count, s32 size);

/*
 * Creates a 0x40-byte child task linked right after parent; if parent is
 * the current task (task_scheduler_root word 4), the child becomes current.
 */
TaskCreateAfterParentTask *task_create_after_parent(TaskCreateAfterParentTask *parent, void *callback) {
    TaskCreateAfterParentTask *task = arena_allocate_counted_flagged_list0(1, 0x40);

    if (task != 0) {
        TaskCreateAfterParentTask *head = (TaskCreateAfterParentTask *)task_scheduler_root;
        u8 zero = 0;

        task->value_20 = lbl_8034C5B8;
        task->next_04 = parent->next_04;
        parent->next_04 = task;
        if (head->next_04 == parent) {
            head->next_04 = task;
        }
        task->callback_00 = callback;
        task->parent_08 = parent;
        task->size_10 = 0;
        task->index_14 = parent->index_14;
        task->flags_18 = zero;
        task->child_count_1b = parent->child_count_1b + 1;
    }

    return task;
}

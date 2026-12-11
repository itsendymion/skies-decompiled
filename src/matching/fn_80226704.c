typedef signed int s32;
typedef unsigned char u8;

typedef struct TaskCreatePayloadAfterParentTask {
    void *callback_00;
    struct TaskCreatePayloadAfterParentTask *next_04;
    struct TaskCreatePayloadAfterParentTask *parent_08;
    void *field_0c;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 pad_19[0x02];
    u8 child_count_1b;
    u8 pad_1c[0x04];
    float value_20;
} TaskCreatePayloadAfterParentTask;

extern char task_scheduler_root[];
extern float lbl_8034C5B8;

extern TaskCreatePayloadAfterParentTask *arena_allocate_counted_flagged_list0(s32 count, s32 size);

/*
 * Creates a child task with `size` extra payload bytes, linked right after
 * parent; if parent is the current task (task_scheduler_root word 4), the child
 * becomes current.
 */
TaskCreatePayloadAfterParentTask *task_create_payload_after_parent(TaskCreatePayloadAfterParentTask *parent, void *callback, s32 size) {
    TaskCreatePayloadAfterParentTask *task = arena_allocate_counted_flagged_list0(1, size + 0x40);

    if (task != 0) {
        TaskCreatePayloadAfterParentTask *head = (TaskCreatePayloadAfterParentTask *)task_scheduler_root;
        u8 zero = 0;

        task->value_20 = lbl_8034C5B8;
        task->next_04 = parent->next_04;
        parent->next_04 = task;
        if (head->next_04 == parent) {
            head->next_04 = task;
        }
        task->callback_00 = callback;
        task->parent_08 = parent;
        task->size_10 = size;
        task->index_14 = parent->index_14;
        task->flags_18 = zero;
        task->child_count_1b = parent->child_count_1b + 1;
    }

    return task;
}

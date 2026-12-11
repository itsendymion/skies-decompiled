typedef signed int s32;
typedef unsigned char u8;

typedef struct TaskCreateAtHeadTask {
    void *callback_00;
    struct TaskCreateAtHeadTask *next_04;
    struct TaskCreateAtHeadTask *parent_08;
    void *field_0c;
    void *field_10;
    s32 index_14;
    u8 flags_18;
    u8 pad_19[0x02];
    u8 child_count_1b;
    u8 pad_1c[0x04];
    float value_20;
} TaskCreateAtHeadTask;

extern char task_scheduler_root[];
extern float lbl_8034C5B8;

extern TaskCreateAtHeadTask *arena_allocate_counted_flagged_list0(s32 count, s32 size);

/*
 * Creates a 0x40-byte child of parent linked after the scheduler anchor
 * (task_scheduler_root word 0), which then points at it. Inherits the parent's index;
 * depth +0x1B = parent's + 1.
 */
TaskCreateAtHeadTask *task_create_at_head(TaskCreateAtHeadTask *parent, void *callback) {
    TaskCreateAtHeadTask *task = arena_allocate_counted_flagged_list0(1, 0x40);

    if (task != 0) {
        task->value_20 = lbl_8034C5B8;
        {
            TaskCreateAtHeadTask **head_slot = (TaskCreateAtHeadTask **)task_scheduler_root;
            TaskCreateAtHeadTask *head = *head_slot;
            u8 zero = 0;

            task->next_04 = head->next_04;
            head->next_04 = task;
            *head_slot = task;
            task->callback_00 = callback;
            task->parent_08 = parent;
            task->field_10 = 0;
            task->index_14 = parent->index_14;
            task->flags_18 = zero;
            task->child_count_1b = parent->child_count_1b + 1;
        }
    }

    return task;
}

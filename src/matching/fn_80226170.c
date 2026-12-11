typedef signed int s32;
typedef unsigned char u8;

typedef struct TaskResetWithLayerTaskTask {
    void *callback_00;
    struct TaskResetWithLayerTaskTask *next_04;
    struct TaskResetWithLayerTaskTask *parent_08;
    void *field_0c;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 pad_19[0x02];
    u8 child_count_1b;
    u8 pad_1c[0x04];
    float value_20;
} TaskResetWithLayerTaskTask;

typedef struct TaskResetWithLayerTaskState {
    void *head_00;
    TaskResetWithLayerTaskTask *tail_04;
    void *current_08;
    void *next_0c;
    u8 pad_10[0x13];
    u8 flag_23;
} TaskResetWithLayerTaskState;

extern TaskResetWithLayerTaskState task_scheduler_root;
extern void *task_root_callbacks_alternate[];
extern s32 task_index_limit;
extern TaskResetWithLayerTaskTask *task_layer5_task;
extern TaskResetWithLayerTaskTask *task_layer4;
extern float lbl_8034C5B8;

extern TaskResetWithLayerTaskTask *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void task_alternate_layer_callback(TaskResetWithLayerTaskTask *task);
extern void task_create_roots(void **callbacks, s32 limit);
extern void task_run_scheduler_pass(void);

void task_reset_with_layer_task(void)
{
    TaskResetWithLayerTaskTask *parent;
    TaskResetWithLayerTaskTask *task;

    {
        TaskResetWithLayerTaskState *state = &task_scheduler_root;

        state->current_08 = 0;
        state->next_0c = 0;
        state->flag_23 = 0;
        task_index_limit = 0x7FFFFFFF;
        task_create_roots(task_root_callbacks_alternate, task_index_limit);
        task_run_scheduler_pass();
    }

    parent = task_layer4;
    task = arena_allocate_counted_flagged_list0(1, 0x40);
    if (task != 0) {
        TaskResetWithLayerTaskState *state = &task_scheduler_root;
        u8 zero = 0;

        task->value_20 = lbl_8034C5B8;
        task->next_04 = parent->next_04;
        parent->next_04 = task;
        if (state->tail_04 == parent) {
            state->tail_04 = task;
        }
        task->callback_00 = task_alternate_layer_callback;
        task->parent_08 = parent;
        task->size_10 = zero;
        task->index_14 = parent->index_14;
        task->flags_18 = zero;
        task->child_count_1b = parent->child_count_1b + 1;
    }

    task_layer5_task = task;
}

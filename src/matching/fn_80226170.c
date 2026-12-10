typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn80226170Task {
    void *callback_00;
    struct Fn80226170Task *next_04;
    struct Fn80226170Task *parent_08;
    void *field_0c;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 pad_19[0x02];
    u8 child_count_1b;
    u8 pad_1c[0x04];
    float value_20;
} Fn80226170Task;

typedef struct Fn80226170State {
    void *head_00;
    Fn80226170Task *tail_04;
    void *current_08;
    void *next_0c;
    u8 pad_10[0x13];
    u8 flag_23;
} Fn80226170State;

extern Fn80226170State task_scheduler_root;
extern void *task_root_callbacks_alternate[];
extern s32 task_index_limit;
extern Fn80226170Task *task_layer5_task;
extern Fn80226170Task *task_layer4;
extern float lbl_8034C5B8;

extern Fn80226170Task *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void task_alternate_layer_callback(Fn80226170Task *task);
extern void task_create_roots(void **callbacks, s32 limit);
extern void task_run_scheduler_pass(void);

void task_reset_with_layer_task(void)
{
    Fn80226170Task *parent;
    Fn80226170Task *task;

    {
        Fn80226170State *state = &task_scheduler_root;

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
        Fn80226170State *state = &task_scheduler_root;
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

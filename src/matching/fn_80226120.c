typedef signed int s32;
typedef unsigned char u8;

typedef struct TaskResetSchedulerState {
    void *head_00;
    void *tail_04;
    void *current_08;
    void *next_0c;
    u8 pad_10[0x13];
    u8 flag_23;
} TaskResetSchedulerState;

extern TaskResetSchedulerState task_scheduler_root;
extern void *task_root_callbacks[];
extern s32 task_index_limit;

extern void task_create_roots(void **callbacks, s32 limit);
extern void task_run_scheduler_pass(void);

void task_reset_scheduler(void)
{
    TaskResetSchedulerState *state = &task_scheduler_root;

    state->current_08 = 0;
    state->next_0c = 0;
    state->flag_23 = 0;
    task_index_limit = 0x7FFFFFFF;
    task_create_roots(task_root_callbacks, task_index_limit);
    task_run_scheduler_pass();
}

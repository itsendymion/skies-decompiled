typedef signed int s32;
typedef unsigned char u8;

typedef struct TaskRunDeferredQueueState {
    u8 pad_00[0x04];
    s32 field_04;
    u8 pad_08[0x0C];
} TaskRunDeferredQueueState;

typedef struct TaskRunDeferredQueueTask {
    void (*callback_00)(struct TaskRunDeferredQueueTask *task);
    u8 pad_04[0x14];
    u8 flags_18;
    u8 pad_19[0x07];
    float value_20;
} TaskRunDeferredQueueTask;

extern TaskRunDeferredQueueState party_route;
extern TaskRunDeferredQueueTask *task_deferred_queue[];
extern s32 task_deferred_count;
extern float lbl_8034C5BC;
extern float lbl_8034C5C0;
extern float lbl_8034C5C4;
extern void deferred_replay_sorted(s32 value);

void task_run_deferred_queue(void) {
    TaskRunDeferredQueueState *state = &party_route;
    TaskRunDeferredQueueTask *task;
    s32 index;
    s32 final_pending = 1;
    s32 state_was_99 = state->field_04 == 99;
    s32 saw_zero = 0;
    float zero_value;

    if (state->field_04 == 99) {
        deferred_replay_sorted(0);
    }

    zero_value = lbl_8034C5BC;
    index = 0;
    while (index < task_deferred_count) {
        task = task_deferred_queue[index];
        if (zero_value == task->value_20 && state->field_04 == 99) {
            saw_zero = 1;
        }

        if (state_was_99 != 0 && task->value_20 > lbl_8034C5C0) {
            deferred_replay_sorted(0);
            state_was_99 = 0;
            saw_zero = 0;
            final_pending = 0;
        } else if (saw_zero != 0 && task->value_20 > lbl_8034C5BC) {
            deferred_replay_sorted(0);
            saw_zero = 0;
            final_pending = 0;
        } else if (final_pending != 0 && task->value_20 > lbl_8034C5C4) {
            deferred_replay_sorted(0);
            final_pending = 0;
        }

        task->flags_18 |= 8;
        task->callback_00(task);
        index++;
    }

    if (final_pending != 0 || state_was_99 != 0 || saw_zero != 0) {
        deferred_replay_sorted(0);
    }
    task_deferred_count = -1;
}
